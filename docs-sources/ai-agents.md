You can take advantage of AI agents and coding assistants when working with Art files in {$product.name$}. Below are some examples of what they can help with:

* Predict what you are about to edit in an Art file and give you auto-complete suggestions to speed up the editing.
* Explain the behavior of a complex state machine in natural language.
* Write documentation for elements of an Art file.
* Change the layout of diagrams by prompting for a new desired diagram layout.

Although Art is a domain specific language which large language models may have got limited training on, most AI coding assistants are able to perform tasks like the ones mentioned above without requiring any special configuration.

However, if you ask an AI agent to do something that requires a deeper understanding of the Art language, for example to edit an Art file, or create new Art files, it may need a little help. If your workspace already contains other Art files, they can help the agent do its work. But even then, it may not get everything correct. 

The way to help an AI agent to perform certain tasks is to provide it with necessary **skills**. An AI skill is a reusable package of instructions on how to complete a task which an AI agent otherwise may be unable to perform correctly. In the {$product.name$} GitHub repository you can find such [skills]({$vars.github.repo$}/tree/main/.agents/skills/):

| Skill | Purpose | 
|----------|:-------------|
| [Art Editing](#art-editing-skill) | Edit existing Art files or create new ones. Build and run Art applications.
| [PR Review](#pr-review-skill) | Review a GitHub pull request for changes to files in the {$product.name$} GitHub repository.

To use these skills, clone the Git repository and add the `.agents` folder to your workspace. You may use the skills without changes, or extend them with additional instructions and guidelines as required.

!!! note
    Different AI tools may look for skills in different places. Refer to the documentation of your AI tool to learn where it expects skills to be located. If you are unsure if your AI tool can see a certain skill, you can ask it (e.g. "What skills do you see?").

## Art Editing Skill
The [art-editing skill]({$vars.github.repo$}/tree/main/.agents/skills/art-editing/SKILL.md) provides an AI agent with instructions and guidelines for correctly editing Art files. It has been created based on the {$product.name$} documentation, its public [samples](samples.md) and [test cases]({$vars.github.repo$}/tree/main/art-comp-test/tests). The skill contains:

* An overview of the Art language
* Best practices and pitfalls (patterns and anti-patterns)
* Instructions for how to build an application with the [Art Compiler](building/art-compiler.md)
* Instructions for how to run a built application

You may extend this skill with guidelines that are specific to your way of using {$product.name$}, for example to enforce specific design rules.

## PR Review Skill
The [pr-review skill]({$vars.github.repo$}/tree/main/.agents/skills/pr-review/SKILL.md) provides an AI agent with instructions on how to review a GitHub pull request which has been raised in the [{$product.name$} GitHub repository]({$vars.github.repo$}). The skill contains:

* Instructions for reviewing changes to the {$product.name$} documentation 
* Instructions for reviewing changes to the {$product.name$} [samples](samples.md) and test cases 

If you are [contributing](contributing.md) to a {$product.name$} public GitHub repository you should use this skill to make an AI review of the changes you propose, before you assign human reviewers to the PR.

You can also use this skill for reviewing PRs that contain Art files in your own Git repositories. Change the skill as required so it contains the instructions you want the AI agent to use.
