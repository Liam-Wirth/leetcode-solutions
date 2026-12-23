import concurrent.futures
import json
import pickle
from typing import Any, Dict

import requests

FILTERED_PROBS_PKL = "assets/filtered_probs.pkl"
FILTERED_PROBS_JSON = "assets/filtered_probs.json"

# The old /api/problems/all/ endpoint is behind Cloudflare now; the public GraphQL list isn't
GRAPHQL_URL = "https://leetcode.com/graphql"
PAGE_SIZE = 100  # the API caps a page at 100 no matter what limit is asked for

QUERY = """
query problemList($skip: Int, $limit: Int) {
    questionList(categorySlug: "", limit: $limit, skip: $skip, filters: {}) {
        totalNum
        data {
            questionFrontendId
            questionId
            title
            titleSlug
        }
    }
}
"""

HEADERS = {
    "Content-Type": "application/json",
    "Referer": "https://leetcode.com/problemset/",
    "User-Agent": "Mozilla/5.0",
}


def _fetch_page(skip: int) -> Dict[str, Any]:
    response = requests.post(
        GRAPHQL_URL,
        json={"query": QUERY, "variables": {"skip": skip, "limit": PAGE_SIZE}},
        headers=HEADERS,
        timeout=30,
    )
    response.raise_for_status()
    return response.json()["data"]["questionList"]


def refresh_problem_list() -> Dict[str, Dict[str, Any]]:
    """
    Downloads every LeetCode problem and rewrites filtered_probs.pkl/.json.
    Returns the new mapping of frontend id -> {question_id, question__title, question__title_slug}.
    """
    total = _fetch_page(0)["totalNum"]
    with concurrent.futures.ThreadPoolExecutor(max_workers=8) as executor:
        pages = list(executor.map(_fetch_page, range(0, total, PAGE_SIZE)))

    filtered: Dict[str, Dict[str, Any]] = {}
    for page in pages:
        for q in page["data"]:
            filtered[str(q["questionFrontendId"])] = {
                "question_id": int(q["questionId"]),
                "question__title": q["title"].strip(),
                "question__title_slug": q["titleSlug"],
            }

    if len(filtered) < total:
        raise RuntimeError(f"Only got {len(filtered)} of {total} problems; not overwriting the problem list")

    with open(FILTERED_PROBS_PKL, "wb") as f:
        pickle.dump(filtered, f)
    with open(FILTERED_PROBS_JSON, "w") as f:
        json.dump(filtered, f, indent=4)

    return filtered


if __name__ == "__main__":
    print(f"Fetched {len(refresh_problem_list())} problems")
