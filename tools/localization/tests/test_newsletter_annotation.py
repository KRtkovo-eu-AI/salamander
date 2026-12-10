# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-10 | Check the newsletter refresh and click paths. | Queue network work off the menu and recheck validity before opening the current link. | https://github.com/KRtkovo-eu-AI/salamander/pull/980 | GPT-6.2 Sol |
# | 2026-12-10 | Check the newsletter template and the Help menu contract. | The annotation stays on the update notifier and covers every shipped language. | | Grok 4.7 |
"""Contract for the published newsletter annotation and the Help menu item."""

from __future__ import annotations

import json
import re
from datetime import datetime, timezone
from pathlib import Path

REPO = Path(__file__).resolve().parents[3]
TEMPLATE = REPO / "doc" / "newsletter" / "annotation-template.json"
ANNOTATION_URL = "https://samandarin.krtkovo.eu/newsletter/annotation.json"
DATE_ONLY = re.compile(r"^\d{4}-\d{2}-\d{2}$")
TIMESTAMP = re.compile(
    r"^\d{4}-\d{2}-\d{2}[Tt]\d{2}:\d{2}:\d{2}(?:\.\d+)?(?:[Zz]|[+-]\d{2}:\d{2})$"
)


def _shipped_languages() -> set[str]:
    root = REPO / "translations"
    return {path.name for path in root.iterdir() if path.is_dir()} | {"english"}


def _parse_bound(value: str, end: bool) -> datetime:
    if DATE_ONLY.fullmatch(value):
        parsed = datetime.fromisoformat(value).replace(tzinfo=timezone.utc)
        if end:
            parsed = parsed.replace(hour=23, minute=59, second=59, microsecond=999999)
        return parsed
    if not TIMESTAMP.fullmatch(value):
        raise AssertionError(f"annotation bound is not a UTC date or timestamp: {value}")
    normalized = value[:-1] + "+00:00" if value[-1] in "Zz" else value
    return datetime.fromisoformat(normalized).astimezone(timezone.utc)


def test_annotation_template_covers_every_shipped_language():
    document = json.loads(TEMPLATE.read_text(encoding="utf-8"))
    assert document["schemaVersion"] == 1
    assert isinstance(document["validFrom"], str) and isinstance(document["validTo"], str)
    start = _parse_bound(document["validFrom"], False)
    finish = _parse_bound(document["validTo"], True)
    assert start <= finish
    url = document["url"]
    assert isinstance(url, str) and url.startswith("https://") and " " not in url
    host = url[len("https://") :].split("/", 1)[0].split("?", 1)[0].split("#", 1)[0]
    assert host and "@" not in host
    titles = document["title"]
    assert isinstance(titles, dict)
    assert set(titles) == _shipped_languages()
    for language, title in titles.items():
        assert isinstance(title, str) and title.strip(), language
        assert "\n" not in title and "\t" not in title and "\r" not in title, language
        assert title.replace("&", "").strip(), language


def test_help_menu_reads_the_annotation_through_the_update_notifier():
    main_window = (REPO / "src" / "mainwnd3.cpp").read_text(encoding="utf-8")
    plugin = (REPO / "src" / "plugins" / "samandarin" / "native_newsletter.cpp").read_text(encoding="utf-8")
    updater = (REPO / "src" / "plugins" / "samandarin" / "native_updater.cpp").read_text(encoding="utf-8")
    exports = (REPO / "src" / "plugins" / "samandarin" / "samandarin.def").read_text(encoding="utf-8")
    resources = (REPO / "src" / "resource.rh2").read_text(encoding="utf-8")
    project = (REPO / "src" / "plugins" / "samandarin" / "vcxproj" / "samandarin.vcxproj").read_text(encoding="utf-8")

    assert ANNOTATION_URL in plugin
    assert "annotation.json" not in main_window
    assert "Samandarin_QueryNewsletterMenuTitle" in main_window
    assert "Samandarin_OpenNewsletter" in main_window
    assert "CM_HELP_NEWSLETTER" in main_window
    newsletter = main_window.index("mii.ID = CM_HELP_NEWSLETTER;")
    plugin_updates = main_window.rindex("mii.ID = CM_HELP_PLUGINUPDATES;", 0, newsletter)
    assert "popup->InsertItem(taskListIndex + 4, TRUE, &mii);" in main_window[plugin_updates:newsletter]
    assert "popup->InsertItem(taskListIndex + 5, TRUE, &mii);" in main_window[newsletter:]
    removal = main_window.index("popup->RemoveItemsRange(pos - 1, end);")
    assert "CM_HELP_NEWSLETTER" in main_window[removal - 400 : removal]
    assert "EXPORTS Samandarin_QueryNewsletterMenuTitle" in exports
    assert "EXPORTS Samandarin_OpenNewsletter" in exports
    assert "WorkType::Newsletter" in updater
    assert "NativeUpdater_QueueNewsletterFetch" in updater
    assert "#define CM_HELP_NEWSLETTER     2219" in resources
    assert "#define CM_FIND_EXIT             2220" in resources
    assert 'ClCompile Include="..\\native_newsletter.cpp"' in project


def test_help_menu_uses_cached_data_and_rechecks_validity_on_click():
    plugin_root = REPO / "src" / "plugins" / "samandarin"
    plugin = (plugin_root / "native_newsletter.cpp").read_text(encoding="utf-8")
    updater = (plugin_root / "native_updater.cpp").read_text(encoding="utf-8")

    title = plugin[plugin.index("std::wstring CurrentMenuTitle()"):plugin.index("std::wstring CurrentNewsletterUrl()")]
    url = plugin[plugin.index("std::wstring CurrentNewsletterUrl()"):plugin.index("void Newsletter_Fetch(")]
    assert "IsNewsletterActive(gNewsletter.Annotation, now)" in title
    assert "IsNewsletterActive(gNewsletter.Annotation, now)" in url

    query = plugin[plugin.index("bool QueryNewsletterMenuTitle("):plugin.index("bool OpenNewsletter(")]
    assert "CurrentMenuTitle()" in query
    assert "NativeUpdater_QueueNewsletterFetch()" in query
    assert "DownloadNewsletter(" not in query and "HttpGet(" not in query

    click = plugin[plugin.index("bool OpenNewsletter("):plugin.index('extern "C"')]
    assert click.index("CurrentNewsletterUrl()") < click.index("if (!IsNewsletterUrlAllowed(url)) return false;")
    assert click.index("if (!IsNewsletterUrlAllowed(url)) return false;") < click.index("ShellExecuteW(")

    queue = updater[updater.index("void QueueNewsletterFetch()"):updater.index("void NativeUpdater_QueueNewsletterFetch()")]
    assert queue.index("Newsletter_ClaimRefresh()") < queue.index("item.Type = WorkType::Newsletter")
    assert "if (!QueueWork(std::move(item), false))\n        Newsletter_ReleaseRefreshClaim();" in queue
    assert "item.Type == WorkType::Newsletter) Newsletter_Fetch(&gStopRequested);" in updater
