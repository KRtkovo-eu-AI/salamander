(() => {
  const OWNER = "KRtkovo-eu-AI";
  const REPO = "salamander";

  // Assets shown in the Download block for the latest release.
  // The global total below intentionally counts ALL release assets from ALL public releases.
  const LATEST_ASSET_RE = /_win_x64\.(exe|zip)$/i;

  const info = document.getElementById("latest-release-info");
  const list = document.getElementById("latest-release-downloads");

  if (!info || !list) {
    return;
  }

  const getLocale = () => window.SamandarinI18n?.getIntlLocale?.() || undefined;
  const t = (key, fallback) => window.SamandarinI18n?.t(key) || fallback;

  const getNumberFormatter = () => new Intl.NumberFormat(getLocale());
  const getSizeFormatter = () => new Intl.NumberFormat(getLocale(), {
    maximumFractionDigits: 1
  });

  const apiUrl = `https://api.github.com/repos/${OWNER}/${REPO}/releases?per_page=100`;

  const preferredOrder = (name) => {
    const lower = name.toLowerCase();
    if (lower.endsWith(".exe")) return 0;
    if (lower.endsWith(".zip")) return 1;
    return 2;
  };

  const describeAsset = (name, quiet = false) => {
    const lower = name.toLowerCase();
    if (lower.endsWith(".exe")) {
      return t("download.installer", "Installer/Extract portable");
    }
    if (lower.endsWith(".zip")) {
      return quiet ? t("intro.downloadZip", "Portable ZIP") : t("download.zip", "ZIP archive");
    }
    return t("chrome.download", "Download");
  };

  const formatSize = (bytes) => {
    const value = Number(bytes);
    if (!Number.isFinite(value)) return "";
    return `${getSizeFormatter().format(value / 1048576)} MB`;
  };

  const formatCount = (value) => getNumberFormatter().format(Number(value || 0));

  const formatDownloads = (value) => {
    const count = Number(value || 0);
    return `${getNumberFormatter().format(count)} ${count === 1 ? t("download.one", "download") : t("download.many", "downloads")}`;
  };

  const formatDate = (isoString) => {
    if (!isoString) return "";
    return new Intl.DateTimeFormat(getLocale(), {
      year: "numeric",
      month: "short",
      day: "numeric"
    }).format(new Date(isoString));
  };

  const getNextLink = (linkHeader) => {
    if (!linkHeader) return null;

    for (const part of linkHeader.split(",")) {
      const match = part.match(/<([^>]+)>;\s*rel="([^"]+)"/);
      if (match && match[2] === "next") {
        return match[1];
      }
    }

    return null;
  };

  async function fetchAllReleases() {
    const releases = [];
    let url = apiUrl;

    while (url) {
      const response = await fetch(url, {
        cache: "no-store",
        headers: {
          "Accept": "application/vnd.github+json",
          "X-GitHub-Api-Version": "2022-11-28"
        }
      });

      if (!response.ok) {
        throw new Error(`GitHub API returned ${response.status}`);
      }

      const page = await response.json();
      releases.push(...page);

      url = getNextLink(response.headers.get("Link"));
    }

    return releases;
  }

  async function loadLatestReleaseDownloads() {
    const releases = await fetchAllReleases();
    const publicReleases = releases.filter((release) => !release.draft);

    const latest = publicReleases
      .slice()
      .sort((a, b) =>
        new Date(b.published_at || b.created_at) -
        new Date(a.published_at || a.created_at)
      )[0];

    if (!latest) {
      throw new Error("No public GitHub release found.");
    }

    // Same principle as github-release-stats: sum download_count across assets from all releases.
    const allReleaseDownloads = publicReleases.reduce((releaseSum, release) => {
      const assetDownloads = (release.assets || []).reduce((assetSum, asset) => {
        return assetSum + Number(asset.download_count || 0);
      }, 0);

      return releaseSum + assetDownloads;
    }, 0);

    const assets = (latest.assets || [])
      .filter((asset) => LATEST_ASSET_RE.test(asset.name))
      .sort((a, b) =>
        preferredOrder(a.name) - preferredOrder(b.name) ||
        a.name.localeCompare(b.name)
      );

    if (assets.length === 0) {
      throw new Error(`Release ${latest.tag_name} has no matching x64 .exe/.zip assets.`);
    }

    const latestReleaseDownloads = assets.reduce((sum, asset) => {
      return sum + Number(asset.download_count || 0);
    }, 0);

    renderReleaseDownloads(latest, assets, allReleaseDownloads, latestReleaseDownloads);
    window.__samandarinLatestReleaseRender = () => renderReleaseDownloads(latest, assets, allReleaseDownloads, latestReleaseDownloads);
  }

  function renderReleaseDownloads(latest, assets, allReleaseDownloads, latestReleaseDownloads) {
    const releaseName = latest.tag_name || latest.name || "GitHub release";
    const published = formatDate(latest.published_at || latest.created_at);
    const quiet = info.dataset.releaseSummary === "quiet";

    info.replaceChildren();

    const latestLabel = document.createElement("strong");
    latestLabel.textContent = `${t("download.latestRelease", "Latest release:")} `;

    const releaseLink = document.createElement("a");
    releaseLink.href = latest.html_url;
    releaseLink.textContent = releaseName;

    info.append(latestLabel, releaseLink);

    if (published) {
      info.append(`${t("download.published", ", published")} ${published}`);
    }

    if (quiet) {
      const allStat = document.getElementById("download-stat-all");
      const latestStat = document.getElementById("download-stat-latest");
      const allLabel = document.getElementById("download-stat-all-label");
      const latestLabel = document.getElementById("download-stat-latest-label");
      if (allStat) allStat.textContent = formatCount(allReleaseDownloads);
      if (latestStat) latestStat.textContent = formatCount(latestReleaseDownloads);
      if (allLabel) allLabel.textContent = t("download.acrossAllReleases", "across all releases");
      if (latestLabel) latestLabel.textContent = t("download.latestReleaseDownloads", "Latest release downloads:").replace(/:\s*$/, "");

      list.replaceChildren();
      for (const asset of assets) {
        const li = document.createElement("li");
        const link = document.createElement("a");
        link.href = asset.browser_download_url;
        link.textContent = describeAsset(asset.name, true);
        const size = document.createElement("span");
        size.textContent = formatSize(asset.size);
        const downloads = document.createElement("span");
        downloads.textContent = formatDownloads(asset.download_count);
        li.append(link, size, downloads);
        list.append(li);
      }
      return;
    }

    info.append(document.createElement("br"));

    const allDownloadsLabel = document.createElement("strong");
    allDownloadsLabel.textContent = `${t("download.totalDownloads", "Total downloads:")} `;
    info.append(allDownloadsLabel, `${formatDownloads(allReleaseDownloads)} ${t("download.acrossAllReleases", "across all releases")}`);

    info.append(document.createElement("br"));

    const latestDownloadsLabel = document.createElement("strong");
    latestDownloadsLabel.textContent = `${t("download.latestReleaseDownloads", "Latest release downloads:")} `;
    info.append(latestDownloadsLabel, formatDownloads(latestReleaseDownloads));

    list.replaceChildren();

    for (const asset of assets) {
      const li = document.createElement("li");

      const link = document.createElement("a");
      link.href = asset.browser_download_url;
      link.setAttribute("aria", "button");
      link.textContent = describeAsset(asset.name);

      const details = ` ~ ${formatSize(asset.size)}`;
      const downloads = `; ${formatDownloads(asset.download_count)}`;

      li.append(link, details, downloads);
      list.append(li);
    }
  }

  window.addEventListener("samandarin:locale-change", () => {
    window.__samandarinLatestReleaseRender?.();
  });

  loadLatestReleaseDownloads().catch((error) => {
    console.warn("Could not load latest GitHub release downloads:", error);
    info.textContent = t("download.failed", "Could not load latest GitHub release data. Showing fallback download links.");
  });
})();
