---
name: pr-review
description: Guide for how to review a GitHub Pull Request (PR) and how to report the result of the review.
---

# PR Review
Obtain information about code changes in a PR, review the changes and output a report in markdown format.

**Prerequisites:** GitHub CLI (`gh`) must be installed and authenticated (`gh auth login`).

## Locate the PR
PRs are located in the same GitHub repository as this skill file.

If the user provides a pull request URL, use it directly with `gh pr view` and `gh pr diff`.

If the user provides only a PR number, run `gh repo view` from the root of the repository containing the PR to determine its `OWNER/REPO`, then pass that to `gh`:

```sh
gh repo view --json nameWithOwner --jq .nameWithOwner
gh pr view <NUMBER> --repo <OWNER/REPO> --json url
gh pr diff <NUMBER> --repo <OWNER/REPO>
```

Use the url returned by `gh pr view` verbatim in the review report or response. Do not construct the PR URL yourself.

If the current repository cannot be identified, or the PR number could refer to more than one repository, ask the user for the PR URL.

## Obtain changes from the PR
Use the GitHub command-line tool (`gh`) for fetching information about the changes in the PR. If the user is not authenticated tell him to do so before proceeding.

Do not try to get the PR changes using some other means than the `gh` tool.

Do not consider any existing review comments for the PR; always review the changes as if there were no previous comments.

If the specified PR number is not valid (does not exist) stop and inform the user.

## Review PR changes
There are two main types of changes to review: 

1) Code changes (files located under the `art-samples` and `art-comp-test` folders). For these, focus on correctness, readability, maintainability, and adherence to coding standards. If the PR contains .art files, refer to the skill `art-editing` for further guidance on how to review them.

2) Documentation changes (files located under the `docs-sources` folder). For these, focus on clarity, accuracy, consistency, and completeness. Report on spelling errors and grammatical mistakes. Suggest simpler ways to express things where applicable.

Do not comment on code or documentation that is not part of the reviewed changes, except when it is necessary to provide context or clarification for the review comments.

## Report result of review
Write the result of the review to a markdown file and place it in the "pr-reviews" folder (which is not committed to Git).

Name the file `PRXXX_review.md` where XXX is the PR number. If such a file already exists (because the PR was already reviewed before), append a number to the file name, e.g. `PRXXX_review_1.md`, to avoid overwriting existing files.

The review should start with a summary of the PR changes, and then use a numbered list for each review comment. Where possible include a reference to the changed file (file name and line number).

At the end of the review, include a note with the text "This review was performed by AI using the `pr-review` skill." where `pr-review` is a hyperlink to this skill file.

Finally, open the markdown file in VS Code and ask the user to copy its contents and paste it as a comment in the PR. Print the URL of the PR obtained from `gh pr view`, so the user can just click it to open the PR in the web browser.

