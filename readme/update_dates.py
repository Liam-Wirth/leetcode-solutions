from typing import Dict, Any

from readme.api_testing import fetch_first_solve_date


def update_dates(
    problem_entries: Dict[str, Any],
    username: str,
    force_update: bool = False,
) -> None:
    """
    Replaces git-derived dates with the real first-solve date from the LeetCode API.
    Entries already sourced from the API are skipped unless force_update is set.
    Problems the API has no accepted submission for keep their git date.
    """
    for prob_id, entry in problem_entries.items():
        slug = entry.get("slug")
        if not slug:
            continue
        if entry.get("date_source") == "api" and not force_update:
            continue

        try:
            solve_date = fetch_first_solve_date(username, slug)
        except Exception as e:
            print(f"[update_dates] Problem {prob_id}: API error, keeping existing date ({e})")
            continue

        if solve_date is None:
            print(f"[update_dates] No accepted submission found for {prob_id}")
            continue

        entry["date"] = int(solve_date.timestamp())
        entry["date_source"] = "api"
