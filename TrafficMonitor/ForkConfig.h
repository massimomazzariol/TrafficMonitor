#pragma once
//Everything that belongs to this fork in one place: where it lives on GitHub,
//which internet services it contacts, and the timings it adds.

//"owner/repository" on GitHub. Change it here and every URL below follows.
#define FORK_GITHUB_OWNER L"massimomazzariol"
#define FORK_GITHUB_REPOSITORY FORK_GITHUB_OWNER L"/TrafficMonitor"
#define FORK_GITHUB_BRANCH L"master"

namespace ForkConfig
{
    constexpr wchar_t HTTPS_SCHEME[] = L"https://";
    constexpr wchar_t MAILTO_SCHEME[] = L"mailto:";     //added to a translator's e-mail address in the About dialog

    //Repository page (About dialog)
    constexpr wchar_t GITHUB_REPO_URL[] = L"https://github.com/" FORK_GITHUB_REPOSITORY;

    //About dialog: who maintains the fork, the people credited in the README, where to report bugs
    constexpr wchar_t MAINTAINER_NAME[] = L"Massimo Mazzariol";
    constexpr wchar_t MAINTAINER_URL[] = L"https://github.com/" FORK_GITHUB_OWNER;
    constexpr wchar_t CONTRIBUTORS_URL[] = L"https://github.com/" FORK_GITHUB_REPOSITORY L"#contributors";
    constexpr wchar_t ISSUES_URL[] = L"https://github.com/" FORK_GITHUB_REPOSITORY L"/issues";

    //Help menu: FAQ (English, kept in the fork) and the change log (the fork's release notes)
    constexpr wchar_t FAQ_URL[] = L"https://github.com/" FORK_GITHUB_REPOSITORY L"/blob/" FORK_GITHUB_BRANCH L"/Help_en-us.md";
    constexpr wchar_t RELEASES_URL[] = L"https://github.com/" FORK_GITHUB_REPOSITORY L"/releases";

    //Update manifest: the raw file first, the GitHub page as fallback
    constexpr wchar_t UPDATE_INFO_URL[] = L"https://raw.githubusercontent.com/" FORK_GITHUB_REPOSITORY L"/" FORK_GITHUB_BRANCH L"/version_utf8.info";
    constexpr wchar_t UPDATE_INFO_FALLBACK_URL[] = L"https://github.com/" FORK_GITHUB_REPOSITORY L"/blob/" FORK_GITHUB_BRANCH L"/version_utf8.info";

    //version_utf8.info node that holds the download links
    constexpr wchar_t UPDATE_INFO_SOURCE_NODE[] = L"GitHub";

    //Update downloads are accepted only below this path (it follows HTTPS_SCHEME)
    constexpr wchar_t TRUSTED_DOWNLOAD_PREFIX[] = L"github.com/" FORK_GITHUB_REPOSITORY L"/";

    //Public IP lookup (Network info dialog). Both services return the IP only, no location.
    constexpr wchar_t PUBLIC_IP_URL_V4[] = L"https://api.ipify.org?format=json";
    constexpr wchar_t PUBLIC_IP_URL_V6[] = L"https://api6.ipify.org?format=json";
    constexpr wchar_t PUBLIC_IP_JSON_KEY[] = L"ip";
    //Fallback where ipify is unreachable (some networks, e.g. in China): Cloudflare's plain-text trace page
    constexpr wchar_t PUBLIC_IP_FALLBACK_URL_V4[] = L"https://1.1.1.1/cdn-cgi/trace";
    constexpr wchar_t PUBLIC_IP_FALLBACK_URL_V6[] = L"https://[2606:4700:4700::1111]/cdn-cgi/trace";
    constexpr wchar_t PUBLIC_IP_FALLBACK_KEY[] = L"ip=";
    constexpr wchar_t IP_ADDRESS_CHARS[] = L"0123456789abcdefABCDEF.:";     //IPv4 and IPv6 digits and separators

    //Double-click "Open specified program": Explorer starts it, so it runs without TrafficMonitor's administrator rights
    constexpr wchar_t EXPLORER_EXE[] = L"explorer.exe";

    //Largest HTTP response read by CCommon::GetURL (update info, plugin list, public IP): more is refused
    constexpr int GET_URL_MAX_CHARS = 1024 * 1024;

    //Settings template next to the exe: copied to config.ini when there is none yet (first start)
    constexpr wchar_t DEFAULT_CONFIG_FILE_NAME[] = L"default_config.ini";

    //Network monitoring after sleep/hibernate
    constexpr UINT RESUME_RETRY_INTERVAL_MS = 10000;        //how often the adapters are checked again after resume
    constexpr unsigned int RESUME_MAX_RETRIES = 30;         //then give up (30 x 10 s = 5 minutes)
    constexpr ULONGLONG MAX_SAMPLE_GAP_MS = 30000;          //a longer gap between two samples means the PC was asleep: drop that sample
    constexpr int FALLBACK_SAMPLE_SPAN_MS = 1000;           //used when the measured interval is not valid

    //On exit, how long the main window waits for the monitoring thread to finish its current reading
    constexpr ULONGLONG MONITOR_THREAD_EXIT_TIMEOUT_MS = 5000;
}

//Links to upstream TrafficMonitor and the projects it uses (About, Help, skins, plugins).
//Everything comes from GitHub: the upstream Gitee mirror is only linked in the About dialog.
#define UPSTREAM_GITHUB L"https://github.com/zhongyang219/"

namespace UpstreamLinks
{
    constexpr wchar_t AUTHOR_MAIL[] = L"mailto:zhongyang219@hotmail.com";
    constexpr wchar_t GITEE_REPO[] = L"https://gitee.com/zhongyang219/TrafficMonitor";

    constexpr wchar_t WIKI_ZH[] = UPSTREAM_GITHUB L"TrafficMonitor/wiki";
    constexpr wchar_t WIKI_EN[] = UPSTREAM_GITHUB L"TrafficMonitor/wiki/Home_en";
    constexpr wchar_t SKIN_GUIDE[] = UPSTREAM_GITHUB L"TrafficMonitor/wiki/%E7%9A%AE%E8%82%A4%E5%88%B6%E4%BD%9C%E6%95%99%E7%A8%8B";
    constexpr wchar_t PLUGIN_DEV_GUIDE[] = UPSTREAM_GITHUB L"TrafficMonitor/wiki/%E6%8F%92%E4%BB%B6%E5%BC%80%E5%8F%91%E6%8C%87%E5%8D%97";

    //Skin list page (its file name is Chinese, percent-encoded here)
    constexpr wchar_t SKIN_DOWNLOAD[] = UPSTREAM_GITHUB L"TrafficMonitorSkin/blob/master/%E7%9A%AE%E8%82%A4%E4%B8%8B%E8%BD%BD.md";

    constexpr wchar_t PLUGIN_DOWNLOAD[] = UPSTREAM_GITHUB L"TrafficMonitorPlugins/blob/main/download/plugin_download.md";
    //Latest plugin versions, read with the update check when plugins are installed
    constexpr wchar_t PLUGIN_VERSIONS[] = L"https://raw.githubusercontent.com/zhongyang219/TrafficMonitorPlugins/main/plugins_version.xml";

    constexpr wchar_t MUSICPLAYER2[] = UPSTREAM_GITHUB L"MusicPlayer2";
    constexpr wchar_t SIMPLENOTEPAD[] = UPSTREAM_GITHUB L"SimpleNotePad";
    constexpr wchar_t LIBREHARDWAREMONITOR[] = L"https://github.com/LibreHardwareMonitor/LibreHardwareMonitor";
    constexpr wchar_t TINYXML2[] = L"https://github.com/leethomason/tinyxml2";
}
