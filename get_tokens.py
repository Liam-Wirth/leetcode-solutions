#!/usr/bin/env python3
"""Copy your LeetCode cookies from a logged-in browser into .env."""
import glob
import os
import sys

import browser_cookie3

REPO_ROOT = os.path.dirname(os.path.abspath(__file__))
ENV_PATH = os.path.join(REPO_ROOT, ".env")

# cookie name -> .env key
COOKIES = {
    "LEETCODE_SESSION": "LEETCODE_SESSION",
    "csrftoken": "LEETCODE_CSRF_TOKEN",
    "cf_clearance": "LEETCODE_CF_CLEARANCE",
}

BROWSERS = ["chrome", "firefox", "safari", "brave", "edge", "chromium"]

# Newer Firefox versions on Linux keep profiles here, where browser_cookie3 doesn't look
FIREFOX_XDG_COOKIES = os.path.join(
    os.environ.get("XDG_CONFIG_HOME") or os.path.expanduser("~/.config"),
    "mozilla/firefox/*/cookies.sqlite",
)


def find_cookies() -> dict[str, str]:
    # (browser, cookie file); None lets browser_cookie3 find the file itself
    sources: list[tuple[str, str | None]] = [(name, None) for name in BROWSERS]
    sources += [("firefox", path) for path in glob.glob(FIREFOX_XDG_COOKIES)]
    skipped: list[str] = []
    for name, path in sources:
        label = f"{name} ({path})" if path else name
        try:
            jar = getattr(browser_cookie3, name)(cookie_file=path, domain_name="leetcode.com")
        except Exception as e:
            skipped.append(f"{label}: {e}")
            continue
        found = {c.name: c.value for c in jar}
        if "LEETCODE_SESSION" in found:
            print(f"Using cookies from {name}")
            return found
        skipped.append(f"{label}: not logged in to LeetCode")
    sys.exit("\n".join(["No logged-in LeetCode session found in any browser.", *skipped]))


def main() -> None:
    found = find_cookies()
    new = {env: found[cookie] for cookie, env in COOKIES.items() if cookie in found}
    # The GraphQL client in readme/api_testing.py reads the session cookie from this key
    new["LEETCODE_API_KEY"] = new["LEETCODE_SESSION"]

    lines: list[str] = []
    if os.path.exists(ENV_PATH):
        with open(ENV_PATH) as f:
            lines = [ln for ln in f.read().splitlines() if ln.split("=", 1)[0] not in new]
    lines += [f"{k}={v}" for k, v in new.items()]

    fd = os.open(ENV_PATH, os.O_WRONLY | os.O_CREAT | os.O_TRUNC, 0o600)
    with os.fdopen(fd, "w") as f:
        f.write("\n".join(lines) + "\n")
    missing = [env for env in COOKIES.values() if env not in new]
    print(f"Wrote {ENV_PATH}")
    if missing:
        print(f"Not found in browser: {', '.join(missing)}")


if __name__ == "__main__":
    main()
