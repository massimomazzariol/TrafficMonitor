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

    //Settings template next to the exe: copied to config.ini when there is none yet (first start)
    constexpr wchar_t DEFAULT_CONFIG_FILE_NAME[] = L"default_config.ini";

    //Network monitoring after sleep/hibernate
    constexpr UINT RESUME_RETRY_INTERVAL_MS = 10000;        //how often the adapters are checked again after resume
    constexpr unsigned int RESUME_MAX_RETRIES = 30;         //then give up (30 x 10 s = 5 minutes)
    constexpr ULONGLONG MAX_SAMPLE_GAP_MS = 30000;          //a longer gap between two samples means the PC was asleep: drop that sample
    constexpr int FALLBACK_SAMPLE_SPAN_MS = 1000;           //used when the measured interval is not valid
}
