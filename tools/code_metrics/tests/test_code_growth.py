# SPDX-FileCopyrightText: 2026 Open Salamander Authors
# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later

# | Date | Summary | Reason | Ticket | Model |
# | 2026-11-26 | Reject continue-on-error on the reusable cleanup call. | GitHub treats that key as an invalid workflow and leaves the required checks pending. | https://github.com/KRtkovo-eu-AI/salamander/pull/843 | Grok 4.7 |
# | 2026-11-25 | Expect gh-based cleanup that cannot skip the real checks. | The pull request showed cancelled and unexpanded skipped jobs after ready for review. | https://github.com/KRtkovo-eu-AI/salamander/pull/843 | Grok 4.7 |
# | 2026-11-04 | Expect one queued source-growth run on Ubuntu. | The report was occupying Windows runners beside the test workflow. | | Grok 4.7 |

import json
import subprocess
import sys
from pathlib import Path


ROOT = Path(__file__).resolve().parents[3]
REPORT = ROOT / "tools" / "code_metrics" / "report_code_growth.py"
RELEASE_REPORTS = ROOT / "tools" / "code_metrics" / "generate_release_reports.py"
WORKFLOW = ROOT / ".github" / "workflows" / "code-growth.yml"
COMMENT_WORKFLOW = ROOT / ".github" / "workflows" / "code-growth-comment.yml"
PR_BUILD = ROOT / ".github" / "workflows" / "pr-msbuild.yml"
DIRECTORY_TARGETS = ROOT / "Directory.Build.targets"


def git(repository: Path, *args: str) -> str:
    return subprocess.check_output(["git", "-C", str(repository), *args], text=True).strip()


def create_repository(path: Path) -> None:
    subprocess.run(["git", "init", "-q", str(path)], check=True)
    subprocess.run(["git", "-C", str(path), "config", "user.name", "Code Growth Test"], check=True)
    subprocess.run(["git", "-C", str(path), "config", "user.email", "test@example.invalid"], check=True)


def test_report_compares_source_without_building_release(tmp_path: Path) -> None:
    repository = tmp_path / "repo"
    repository.mkdir()
    create_repository(repository)
    source = repository / "src" / "main.cpp"
    source.parent.mkdir()
    source.write_text("int CExample::Small() { return 1; }\n", encoding="utf-8")
    subprocess.run(["git", "-C", str(repository), "add", "."], check=True)
    subprocess.run(["git", "-C", str(repository), "commit", "-q", "-m", "baseline"], check=True)
    baseline_commit = git(repository, "rev-parse", "HEAD")
    subprocess.run(["git", "-C", str(repository), "tag", "5.0-samandarin-0.9"], check=True)
    subprocess.run(["git", "-C", str(repository), "tag", "-a", "5.0-samandarin-0.14", "-m", "release"], check=True)

    source.write_text(
        "int CExample::Small() { return 1; }\n"
        "int CExample::Larger(int value) {\n"
        "    if (value > 0) {\n"
        "        return value;\n"
        "    }\n"
        "    return 0;\n"
        "}\n",
        encoding="utf-8",
    )
    output_json = tmp_path / "report.json"
    output_markdown = tmp_path / "report.md"
    subprocess.run(
        [
            sys.executable,
            str(REPORT),
            "--repository-root", str(repository),
            "--current-label", "test-head",
            "--output-json", str(output_json),
            "--output-markdown", str(output_markdown),
        ],
        check=True,
    )

    report = json.loads(output_json.read_text(encoding="utf-8"))
    assert report["metric"] == "source-nloc"
    assert report["baseline"] == {
        "tag": "5.0-samandarin-0.14",
        "version": "0.14",
        "commit": baseline_commit,
    }
    assert report["comparison"]["summary"]["deltaNloc"] > 0
    assert report["comparison"]["files"][0]["path"] == "src/main.cpp"
    rendered = output_markdown.read_text(encoding="utf-8")
    assert rendered.splitlines()[0] == "# Source code growth report"


def test_release_report_compares_two_explicit_tags(tmp_path: Path) -> None:
    repository = tmp_path / "repo"
    repository.mkdir()
    create_repository(repository)
    source = repository / "src" / "main.cpp"
    source.parent.mkdir()
    source.write_text("int Small() { return 1; }\n", encoding="utf-8")
    subprocess.run(["git", "-C", str(repository), "add", "."], check=True)
    subprocess.run(["git", "-C", str(repository), "commit", "-q", "-m", "release 0.1"], check=True)
    subprocess.run(["git", "-C", str(repository), "tag", "5.0-samandarin-0.1"], check=True)

    source.write_text("int Small() {\n    return 2;\n}\n", encoding="utf-8")
    subprocess.run(["git", "-C", str(repository), "add", "."], check=True)
    subprocess.run(["git", "-C", str(repository), "commit", "-q", "-m", "release 0.2"], check=True)
    subprocess.run(["git", "-C", str(repository), "tag", "5.0-samandarin-0.2"], check=True)

    output_directory = tmp_path / "reports"
    subprocess.run(
        [
            sys.executable,
            str(RELEASE_REPORTS),
            "--repository-root", str(repository),
            "--output-directory", str(output_directory),
            "5.0-samandarin-0.1", "5.0-samandarin-0.2",
        ],
        check=True,
    )

    output = output_directory / "5.0-samandarin-0.1-to-0.2.md"
    rendered = output.read_text(encoding="utf-8")
    assert "Baseline: **5.0-samandarin-0.1**" in rendered
    assert "Current: **5.0-samandarin-0.2**" in rendered
    assert "NLOC: **1 -> 3** (**+2**)" in rendered


def test_release_report_allows_explicit_initial_non_release_tag(tmp_path: Path) -> None:
    repository = tmp_path / "repo"
    repository.mkdir()
    create_repository(repository)
    source = repository / "src" / "main.cpp"
    source.parent.mkdir()
    source.write_text("int Original() { return 1; }\n", encoding="utf-8")
    subprocess.run(["git", "-C", str(repository), "add", "."], check=True)
    subprocess.run(["git", "-C", str(repository), "commit", "-q", "-m", "original"], check=True)
    subprocess.run(["git", "-C", str(repository), "tag", "original_code_synced"], check=True)

    source.write_text("int Release() {\n    return 2;\n}\n", encoding="utf-8")
    subprocess.run(["git", "-C", str(repository), "add", "."], check=True)
    subprocess.run(["git", "-C", str(repository), "commit", "-q", "-m", "release"], check=True)
    subprocess.run(["git", "-C", str(repository), "tag", "5.0-samandarin-0.1"], check=True)

    output_directory = tmp_path / "reports"
    subprocess.run(
        [
            sys.executable,
            str(RELEASE_REPORTS),
            "--repository-root", str(repository),
            "--output-directory", str(output_directory),
            "--allow-initial-tag",
            "original_code_synced", "5.0-samandarin-0.1",
        ],
        check=True,
    )

    output = output_directory / "original_code_synced-to-0.1.md"
    rendered = output.read_text(encoding="utf-8")
    assert "Baseline: **original_code_synced**" in rendered
    assert "Current: **5.0-samandarin-0.1**" in rendered


def test_report_compares_to_explicit_pull_request_base_without_release_tags(tmp_path: Path) -> None:
    repository = tmp_path / "repo"
    repository.mkdir()
    create_repository(repository)
    source = repository / "src" / "main.cpp"
    source.parent.mkdir()
    source.write_text("int Small() { return 1; }\n", encoding="utf-8")
    subprocess.run(["git", "-C", str(repository), "add", "."], check=True)
    subprocess.run(["git", "-C", str(repository), "commit", "-q", "-m", "base"], check=True)
    base_commit = git(repository, "rev-parse", "HEAD")

    source.write_text("int Small() { return 1; }\nint Larger() { return 2; }\n", encoding="utf-8")
    output_json = tmp_path / "report.json"
    output_markdown = tmp_path / "report.md"
    subprocess.run(
        [
            sys.executable,
            str(REPORT),
            "--repository-root", str(repository),
            "--baseline-commit", base_commit,
            "--baseline-label", "PR base branch",
            "--current-label", "PR head",
            "--title", "Source code growth compared with the base branch",
            "--output-json", str(output_json),
            "--output-markdown", str(output_markdown),
        ],
        check=True,
    )

    report = json.loads(output_json.read_text(encoding="utf-8"))
    assert report["baseline"] == {
        "tag": "PR base branch",
        "version": "",
        "commit": base_commit,
    }
    assert report["comparison"]["summary"]["deltaNloc"] > 0
    rendered = output_markdown.read_text(encoding="utf-8")
    assert rendered.splitlines()[0] == "# Source code growth compared with the base branch"
    assert "Baseline: **PR base branch**" in rendered


def reusable_keep_latest_job(workflow: str) -> str:
    start = workflow.index("  keep-latest:\n")
    job = workflow[start:workflow.index("\n\n", start)]
    assert "uses: ./.github/workflows/keep-latest-pr-run.yml" in job
    # continue-on-error is not a supported key on a reusable workflow call.
    # GitHub rejects the file and the required checks stay pending.
    assert "continue-on-error:" not in job
    return job


def test_workflow_is_source_only_and_pr_build_calls_codeql_after_success() -> None:
    workflow = WORKFLOW.read_text(encoding="utf-8")
    pr_build = PR_BUILD.read_text(encoding="utf-8")
    targets = DIRECTORY_TARGETS.read_text(encoding="utf-8")
    assert "report_code_growth.py" in workflow
    assert "lizard==1.23.0" in workflow
    assert "<!-- source-code-growth-report -->" in workflow
    assert "<!-- source-code-growth-pr-report -->" in workflow
    assert "--baseline-commit" in workflow
    assert "github.event.pull_request.base.sha" in workflow
    assert workflow.count("github.rest.issues.createComment") == 2
    assert "github.rest.issues.updateComment" in workflow
    assert "github.rest.issues.deleteComment" not in workflow
    assert "github-actions[bot]" in workflow
    assert "Source code growth compared with the latest release" in workflow
    assert "Source code growth compared with the base branch" in workflow
    assert "Publish pull request source growth report" in workflow
    assert "pull-requests: write" in workflow
    assert "msbuild" not in workflow.lower()
    assert "binary-size" not in workflow
    assert "configuration: Release" not in pr_build
    assert "uses: ./.github/workflows/binary-size.yml" not in pr_build
    assert "uses: ./.github/workflows/codeql.yml" in pr_build
    assert "needs.build.result == 'success'" in pr_build
    assert "OpenSalamanderReportCodeGrowth" in targets
    assert "report_code_growth.py" in targets
    assert "'$(Configuration)|$(Platform)' == 'Release|x64'" in targets
    assert "OpenSalamanderReportBinarySize" not in targets
    assert "runs-on: ubuntu-latest" in workflow
    assert "runs-on: windows" not in workflow
    assert "keep-latest-pr-run.yml" in workflow
    assert "workflow_file: code-growth.yml" in workflow
    assert "keep-latest-pr-run.yml" in pr_build
    assert "needs: prepare" in pr_build
    assert "has_build_relevant_changes == 'true') && 'windows-2025' || 'ubuntu-latest'" in pr_build
    keeper = (ROOT / ".github" / "workflows" / "keep-latest-pr-run.yml").read_text(encoding="utf-8")
    assert "actions/github-script" not in keeper
    assert "timeout-minutes: 10" in keeper
    assert 'actions/runs/${id}/cancel' in keeper
    assert '[ "${id}" -ge "${KEEP_CURRENT_RUN_ID}" ]' in keeper
    assert '[ "${event}" != "${KEEP_EVENT_NAME}" ]' in keeper
    assert '[ "${branch}" != "${KEEP_HEAD_BRANCH}" ]' in keeper
    pr_tests = (ROOT / ".github" / "workflows" / "pr-tests.yml").read_text(encoding="utf-8")
    assert "workflow_file: pr-tests.yml" in pr_tests
    assert "needs: keep-latest" in pr_tests
    assert "always() &&" in pr_tests
    assert "(github.event_name != 'pull_request' || github.event.pull_request.draft == false)" in pr_tests
    studio = (ROOT / ".github" / "workflows" / "pr-salamatrix-studio.yml").read_text(encoding="utf-8")
    guard = (ROOT / ".github" / "workflows" / "pr-comments-guard.yml").read_text(encoding="utf-8")
    for caller in (workflow, pr_build, pr_tests, guard, studio):
        reusable_keep_latest_job(caller)
    assert "use-actions-summary: true" in pr_tests
    assert "use-actions-summary: false" not in pr_tests
    assert "workflow_file: pr-comments-guard.yml" in guard
    assert "needs.gate.outputs.should_run == 'true' && 'windows-2022' || 'ubuntu-latest'" in guard


def test_fork_pull_requests_get_source_growth_comments() -> None:
    workflow = WORKFLOW.read_text(encoding="utf-8")
    comment_workflow = COMMENT_WORKFLOW.read_text(encoding="utf-8")

    assert "head.repo.full_name == github.repository" in workflow
    assert "code-growth-comment.yml" in workflow
    assert "workflow_run:" in comment_workflow
    assert "workflows: ['Source Code Growth']" in comment_workflow
    assert "github.event.workflow_run.event == 'pull_request'" in comment_workflow
    assert "github.event.workflow_run.conclusion == 'success'" in comment_workflow
    assert "pull_requests[0]" not in comment_workflow
    assert "head_repository.full_name != github.repository" in comment_workflow
    assert "name: source-code-growth-report" in comment_workflow
    assert "name: source-code-growth-pr-report" in comment_workflow
    assert "github.event.workflow_run.id" in comment_workflow
    assert "head: `${headOwner}:${headBranch}`" in comment_workflow
    assert "item.head.sha === headSha" in comment_workflow
    assert "<!-- source-code-growth-report -->" in comment_workflow
    assert "<!-- source-code-growth-pr-report -->" in comment_workflow
    assert "github.rest.issues.createComment" in comment_workflow
    assert comment_workflow.count("await publish(") == 2
    assert "github.rest.issues.updateComment" in comment_workflow
    assert "github.rest.issues.deleteComment" not in comment_workflow
    assert "github-actions[bot]" in comment_workflow
    assert "# Source code growth compared with the latest release" in comment_workflow
    assert "# Source code growth compared with the base branch" in comment_workflow
    assert "issues: write" in comment_workflow
    assert "pull-requests: write" in comment_workflow
    assert "actions: read" in comment_workflow
    assert "code-growth-comment-${{ github.event.workflow_run.head_repository.full_name }}-${{ github.event.workflow_run.head_branch }}" in comment_workflow
