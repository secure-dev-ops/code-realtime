---
name: art-editing
description: Guidelines for safely and correctly editing Art (.art) files for event-driven realtime applications in Code RealTime.
---

# Art Editing Skill

Use this skill when editing any .art file in this workspace.

## Purpose

Make correct changes to Art models while preserving:
- language validity
- runtime behavior
- model readability
- generated C++ compatibility

## Source of Truth

When in doubt, follow:
- Art language reference: https://secure-dev-ops.github.io/code-realtime/art-lang/
- Validation reference: https://secure-dev-ops.github.io/code-realtime/validation/
- Official tests: https://github.com/secure-dev-ops/code-realtime/tree/main/art-comp-test/tests
- Official samples: https://github.com/secure-dev-ops/code-realtime/tree/main/art-samples
- Art Tutorial exercises: https://github.com/HCL-TECH-SOFTWARE/code-realtime-art-exercises (folders that end with "_solution")
- Other Art files in the workspace

## Core Mental Model

- Capsules are active, event-driven units with state machines.
- Communication happens through typed ports and protocol events, not direct calls.
- Behavior is primarily expressed by transitions and state actions.
- Embedded C++ snippets are implementation details inside the Art structure.

## Editing Rules

### 1. Keep language structure valid

- End declarations with semicolons.
- Use braces consistently for nested constructs.
- Keep multiplicity in square brackets.
- Use valid C++ identifiers for names.
- Never use reserved Art keywords as names.

### 2. Respect naming conventions

- Capsule, protocol, class, and state names: UpperCamelCase.
- Port, part, transition, trigger operation, and event names: lowerCamelCase.
- Transition names should be explicit for readability and inheritance (redefine/exclude).

### 3. Protocol and event correctness

- Define events under in and out according to direction.
- Event can have at most one parameter.
- Avoid pointer/template syntax directly in event parameter types; use typedef/type alias when needed.
- Ensure event type descriptor requirements are satisfied (or use rt::no_descriptor where valid).

### 4. Port and connector correctness

- Connect only compatible ports:
  - same protocol
  - valid conjugation relationship
  - matching multiplicity expectations
- Use service for externally visible capsule interface ports.
- Use behavior only for ports that should dispatch to capsule behavior.
- Use unwired only when dynamic binding is required; prefer wired connectors otherwise.
- If using publish/subscribe or unwired patterns, document runtime connection intent.

### 5. Part correctness

- Choose part kind deliberately:
  - fixed for always-present instances
  - optional for incarnate/destroy lifecycle
  - plugin for import/deport usage (not commonly used)
- Ensure multiplicity matches expected runtime usage.
- If capsule constructor requires extra arguments, define capsule factory logic where needed.

### 6. State machine correctness

- Keep exactly one initial transition per concrete state machine.
- Initial transition has no trigger and no guard.
- Triggered transitions must originate from states (or valid entry/exit special cases).
- For choice and junction, ensure outgoing guards make progress possible.
- Prefer one explicit else path for choices to avoid stuck behavior.
- Keep guards fast and side-effect free.
- Use receive-any triggers carefully for fallback handling.
- For hierarchical states:
  - use entry/exit points intentionally
  - use history and history* only when restore behavior is required

### 7. Inheritance and redefinition safety

- When inheriting capsules/protocols, only redefine what is needed.
- Keep redefine and exclude references consistent with inherited names.
- If redefining the inherited initial transition, ensure resulting model still has exactly one initial transition.
- Remember that excluding states can implicitly exclude dependent transitions.

### 8. Embedded C++ snippet safety

- Keep snippets minimal and local to the owning Art element.
- Add includes in the correct snippet location:
  - rt::header_preface for header dependencies
  - rt::impl_preface for implementation dependencies
- Escape backticks inside snippets when necessary.
- Avoid public capsule members unless required; prefer event-based interactions.
- Prefer explicit, type-safe access to rtdata and avoid casts unless unavoidable.

### 9. File-level snippet and file organization safety

- Use rt::decl and rt::impl at file level only for shared declarations/implementations that do not belong to a specific element.
- Ensure .art filenames are unique where generated .art.h/.art.cpp could otherwise clash.
- Keep related elements grouped in coherent files/folders.

### 10. Preserve behavior while editing

- Do not casually change:
  - port conjugation (remember that the ~ is not part of the port name; it is a separate notation indicating conjugation where a port is declared)
  - multiplicity
  - connector topology
  - transition trigger sets
  - initialization flow
- If behavior must change, update all related ports, protocols, parts, and transitions together.

### 11. File organization

Place each Art element (protocol, capsule etc) in its own file or a logically grouped set of files within the workspace folder. Give the file the same name as the Art element it contains.
Keep related files together in subfolders to maintain a clear project structure.

## Design Guidelines (Patterns and Anti-Patterns)

### 1. Do not use C++ variables for storing state information

- State information should be implemented by Art state machines, and not be stored in C++ member variables.
- Use composite states and nested states to represent complex state information within the Art state machine.

### 2. Prefer internal transitions when possible

- Use internal transitions for handling events that do not require state changes.
- Internal transitions are more efficient in the generated C++ code.
- Beware that an external self-transition involves leaving and re-entering the same state, which will trigger any exit and/or entry action of the state. But if there are no such exit or entry actions, an external self-transition can always be replaced with an internal transition, without changing the behavior of the state machine, and this is preferred.

Here is an example to show the difference in syntax between an internal and an external self-transition:

```art
state Active {
  int_trans: on thePort.anEvent `/* internal transition */`;
};
ext_trans: Active -> Active on thePort.anEvent `/* external self-transition */`;
```

## Practical Editing Workflow

1. Locate impacted capsules/protocols/classes and all references.
2. Edit smallest possible set of Art elements.
3. Re-check connectors, conjugation, multiplicity, and triggers.
4. Re-check inheritance interactions (redefine/exclude).
5. Re-check embedded C++ includes and types.
6. Run validation/build and fix all reported Art errors before finalizing.

## Review Checklist Before Finishing

- Exactly one initial transition in each concrete state machine.
- No unresolved references across files/workspace folders.
- No invalid connector pairings.
- No accidental API changes in service ports.
- Guards are deterministic and side-effect free.
- C++ snippets compile and include dependencies correctly.
- Validation diagnostics are clean or intentionally configured.

## How to build Art applications

When an Art file has been edited and saved, the Art Compiler should be invoked to build the application. The Art Compiler is a Java-based tool that processes Art files, validates them, and generates the necessary code for the application.

In a terminal, cd into the directory containing the TC file (with the .tcjs extension).
If there is no TC file, create a default one app.tcjs in the workspace folder that contains the edited Art file(s):

Content for a default app.tcjs:

```javascript
let tc = TCF.define(TCF.ART_TO_CPP);
tc.cppCodeStandard = 'C++ 17';
tc.topCapsule = 'Top'; 
tc.targetFolder = '<WORKSPACE_FOLDER>_target';
```

Note that the top capsule is often called `Top`, but in an existing application it could have a different name. If you are unsure of which is the top capsule, ask the user.

Replace <WORKSPACE_FOLDER> with the name of the workspace folder containing the edited Art file(s).

Then run the Art Compiler using the command shown below.

```
java -jar 'C:/codert/build/vscode-codert-370/data/extensions/secure-dev-ops.code-realtime-ce-3.7.1/bin/artcompiler.jar' --tc <TC_FILE> --ws <PATH_TO_WORKSPACE> 
```

`<PATH_TO_WORKSPACE>` should be replaced with the actual path to the VS Code workspace file.

`<TC_FILE>` should be replaced with the name of your TC file (e.g., `app.tcjs`).

Note that the full path to the `artcompiler.jar` depends on where the Code RealTime extension is installed in your VS Code environment. The path is printed to the "Art Server" output channel in VS Code when the Code RealTime extension is activated.

**If there are any errors reported by the Art Compiler, or the C++ compiler, review the diagnostics, fix the issues in the Art files, and re-run the Art Compiler until the build succeeds.**

## Running an Art application

After successfully building the Art application using the Art Compiler, you can run the generated executable. The location and name of the executable depend on the target folder specified in the TC file and the top capsule name.

For example, if the target folder is `calculator_target` and the top capsule is `Top`, the executable is typically located at:

```
calculator_target/Top
```

Run the executable from a terminal:

```
./calculator_target/Top -URTS_DEBUG=quit
```

Ensure that any required runtime libraries or environment variables are correctly set up before running the application.

**Note:** Normally an Art application will run until it is explicitly terminated or until it encounters an error that causes it to exit. During development and testing it can be useful to let the application terminate, for example when a test case has completed. This can be accomplished by calling `context()->abort();` in a capsule code snippet.
