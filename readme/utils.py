import os
import re
import git
import datetime
from functools import lru_cache
from typing import List, Optional, Any

def format_problem_name(name: str) -> str:
    """Formats a problem name by replacing hyphens with spaces and capitalizing words."""
    return name.replace("-", " ").title()


@lru_cache(maxsize=None)
def _repo(repo_path: str) -> git.Repo:
    return git.Repo(repo_path)


def commit_date_info(repo_path: str, file_path: str) -> Optional[float]:
    """
    Earliest commit timestamp for a file, following renames.
    Returns now for files with no history yet, and None for README.md.
    """
    if os.path.basename(file_path) == "README.md":
        return None
    out = _repo(repo_path).git.log("--follow", "--format=%at", "--", file_path)
    times = [int(t) for t in out.split()]
    if times:
        return float(min(times))
    return datetime.datetime.now().timestamp()


GENERATED_CHART = re.compile(
    r"# Chart:\n```mermaid\npie title Problems Solved by Language\n.*?```\n"
    r"(?:\s*!\[Ranking Graph\]\([^)]*\)\n)?\n*",
    re.DOTALL,
)


def strip_generated_chart(text: str) -> str:
    return GENERATED_CHART.sub("", text)


def create_markdown_table(sorted_problem_entries: List[Any]) -> tuple[str, int]:
    """Generates a markdown table from the problem entries and counts the ones marked for revisit."""
    markdown_table: str = (
        "| Problem Number | Problem Name | Language | Estimated Solved Date| WriteSolution? |\n"
        "|--------------|----------------|---------|-----------------------|----------------|\n"
    )
    revisit_count = 0

    for problem_number, entry in sorted_problem_entries:
        if not entry["date"] or entry["date"] == float("inf"):
            datestring = "No accepted submission found on API"
        else:
            datestring = datetime.datetime.fromtimestamp(float(entry["date"])).strftime(
                "%B %d, %Y"
            )

        if entry["Tags"] is not None:
            revisit_count += 1

        languages: str = ""
        if entry["languages"]:
            for language in entry["languages"]:  # type: ignore
                temp = f"[{language}]({entry['languages'][language]})"
                languages += temp + ", "

        if entry.get("writeup"):
            markdown_table += (
                f"| {problem_number} | {entry['name']} | {languages} | "
                f"{datestring} | [Yes]({entry['writeup_path']})|\n"
            )
        else:
            markdown_table += (
                f"| {problem_number} | {entry['name']} | {languages} | "
                f"{datestring} | No |\n"
            )

    return markdown_table, revisit_count
