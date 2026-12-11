# SPDX-FileCopyrightText: 2026 Open Samandarin Authors
# SPDX-License-Identifier: GPL-2.0-or-later
# | Date | Summary | Reason | Ticket | Model |
# | 2026-12-11 | Carry refresh and click checks into the multi-item newsletter. | Cover the cached menu, background refresh and URL validation after merging upstream. | https://github.com/KRtkovo-eu-AI/salamander/pull/991 | GPT-6.2 Sol |
# | 2026-12-11 | Check that the newsletter template can publish several items. | Help shows each valid entry in the published order. | | Grok 4.7 |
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


def _assert_annotation_item(item: dict, languages: set[str]) -> None:
    assert isinstance(item["validFrom"], str) and isinstance(item["validTo"], str)
    start = _parse_bound(item["validFrom"], False)
    finish = _parse_bound(item["validTo"], True)
    assert start <= finish
    url = item["url"]
    assert isinstance(url, str) and url.startswith("https://") and " " not in url
    host = url[len("https://") :].split("/", 1)[0].split("?", 1)[0].split("#", 1)[0]
    assert host and "@" not in host
    titles = item["title"]
    assert isinstance(titles, dict)
    assert set(titles) == languages
    for language, title in titles.items():
        assert isinstance(title, str) and title.strip(), language
        assert "\n" not in title and "\t" not in title and "\r" not in title, language
        assert title.replace("&", "").strip(), language


def test_annotation_template_covers_every_shipped_language():
    document = json.loads(TEMPLATE.read_text(encoding="utf-8"))
    assert document["schemaVersion"] == 1
    items = document["items"]
    assert isinstance(items, list) and len(items) >= 2
    languages = _shipped_languages()
    urls = []
    for item in items:
        _assert_annotation_item(item, languages)
        urls.append(item["url"])
    assert len(urls) == len(set(urls))
    assert "items" in document["comment"]
    assert "64" in document["comment"]


def test_help_menu_reads_the_annotation_through_the_update_notifier():
    main_window = (REPO / "src" / "mainwnd3.cpp").read_text(encoding="utf-8")
    plugin = (REPO / "src" / "plugins" / "samandarin" / "native_newsletter.cpp").read_text(encoding="utf-8")
    updater = (REPO / "src" / "plugins" / "samandarin" / "native_updater.cpp").read_text(encoding="utf-8")
    exports = (REPO / "src" / "plugins" / "samandarin" / "samandarin.def").read_text(encoding="utf-8")
    resources = (REPO / "src" / "resource.rh2").read_text(encoding="utf-8")
    project = (REPO / "src" / "plugins" / "samandarin" / "vcxproj" / "samandarin.vcxproj").read_text(encoding="utf-8")

    policy = (REPO / "src" / "plugins" / "samandarin" / "native_newsletter_policy.h").read_text(encoding="utf-8")
    assert ANNOTATION_URL in plugin
    assert "annotation.json" not in main_window
    assert 'root.Find(L"items")' in plugin
    assert "SelectActiveNewsletterItems" in plugin
    assert "kNewsletterMenuItemLimit = 64" in policy
    assert "kNewsletterStoredItemLimit = 64" in policy
    assert "Samandarin_QueryNewsletterMenuItems" in main_window
    assert "Samandarin_OpenNewsletterItem" in main_window
    newsletter = main_window.index("mii.ID = CM_HELP_NEWSLETTER_MIN + index;")
    plugin_updates = main_window.rindex("mii.ID = CM_HELP_PLUGINUPDATES;", 0, newsletter)
    assert "MENU_TYPE_SEPARATOR" in main_window[plugin_updates:newsletter]
    removal = main_window.index("popup->RemoveItemsRange(pos - 1, end);")
    assert "CM_HELP_NEWSLETTER_MAX" in main_window[removal - 700 : removal]
    assert "EXPORTS Samandarin_QueryNewsletterMenuItems" in exports
    assert "EXPORTS Samandarin_OpenNewsletterItem" in exports
    assert "WorkType::Newsletter" in updater
    assert "NativeUpdater_QueueNewsletterFetch" in updater
    assert "#define CM_HELP_NEWSLETTER_MIN   2296" in resources
    assert "#define CM_HELP_NEWSLETTER_MAX   2359" in resources
    assert "#define CM_FIND_SORTMIXED        2295" in resources
    assert "#define CM_ACTIVEHOTPATH_MIN     2400" in resources
    assert "#define CM_HELP_NEWSLETTER     2219" not in resources
    assert 'ClCompile Include="..\\native_newsletter.cpp"' in project


def test_help_menu_uses_cached_items_and_checks_links_on_click():
    plugin_root = REPO / "src" / "plugins" / "samandarin"
    plugin = (plugin_root / "native_newsletter.cpp").read_text(encoding="utf-8")
    policy = (plugin_root / "native_newsletter_policy.h").read_text(encoding="utf-8")
    updater = (plugin_root / "native_updater.cpp").read_text(encoding="utf-8")

    active_items = plugin[plugin.index("std::vector<NewsletterAnnotation> CurrentActiveItems("):
                          plugin.index("std::wstring CurrentMenuTitle()")]
    assert "CurrentFileTime()" in active_items
    assert "SelectActiveNewsletterItems(gNewsletter.Items, now, limit)" in active_items
    selection = policy[policy.index("inline std::vector<NewsletterAnnotation> SelectActiveNewsletterItems("):
                       policy.index("inline std::wstring ResolveNewsletterTitle(")]
    assert "IsNewsletterActive(item, nowFileTime)" in selection

    legacy_title = plugin[plugin.index("std::wstring CurrentMenuTitle()"):
                          plugin.index("std::wstring CurrentNewsletterUrl()")]
    legacy_url = plugin[plugin.index("std::wstring CurrentNewsletterUrl()"):
                        plugin.index("bool LaunchNewsletterUrl(")]
    assert "CurrentActiveItems(1)" in legacy_title
    assert "CurrentActiveItems(1)" in legacy_url

    query = plugin[plugin.index("bool QueryNewsletterMenuTitle("):plugin.index("bool OpenNewsletter(")]
    assert "CurrentMenuTitle()" in query
    assert "SelectActiveNewsletterItems(gNewsletter.Items, now," in query
    assert "gNewsletter.MenuUrls.push_back(item.Url)" in query
    assert query.index("ReleaseSRWLockExclusive(&gNewsletter.Lock)") < query.rindex("NativeUpdater_QueueNewsletterFetch()")
    assert "DownloadNewsletter(" not in query and "HttpGet(" not in query

    click = plugin[plugin.index("bool OpenNewsletter("):plugin.index('extern "C"')]
    assert "return LaunchNewsletterUrl(owner, CurrentNewsletterUrl());" in click
    assert click.index("index >= 0") < click.index("url = gNewsletter.MenuUrls[")
    assert click.index("url = gNewsletter.MenuUrls[") < click.index("return LaunchNewsletterUrl(owner, url);")

    launch = plugin[plugin.index("bool LaunchNewsletterUrl("):plugin.index("void Newsletter_Fetch(")]
    assert launch.index("if (!IsNewsletterUrlAllowed(url)) return false;") < launch.index("ShellExecuteW(")

    queue = updater[updater.index("void QueueNewsletterFetch()"):updater.index("void NativeUpdater_QueueNewsletterFetch()")]
    assert queue.index("Newsletter_ClaimRefresh()") < queue.index("item.Type = WorkType::Newsletter")
    assert "if (!QueueWork(std::move(item), false))\n        Newsletter_ReleaseRefreshClaim();" in queue
    assert "item.Type == WorkType::Newsletter) Newsletter_Fetch(&gStopRequested);" in updater
