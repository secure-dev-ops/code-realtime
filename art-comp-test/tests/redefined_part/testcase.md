---
group: cpp_code_generation
timeout: 2
---
Test redefined part together with inherited, redefined and regular connectors,
and include a regular transition for visual comparison in the state diagram.

Expected structure semantics for `Top`:
- `inheritedConn` is inherited from `Base` and should remain visible as inherited.
- `redefConn` is redefined in `Top` and should be treated as redefined.
- `regularConn` is declared in `Top` and should be treated as a regular connector.
- `excludedConn` is inherited from `Base` and excluded in `Top`; it should be treated as an excluded connector.

Expected state machine semantics for `RTDAgentController`:
- `State1 -> State2 on control.inEvent` remains present.
- `State2 -> State1 on control.inEvent` is a regular transition declared in `RTDAgentController`.

Structure diagram visibility expectation:
- `regularConn` should be visible in both modes as a regular connector.
- `excludedConn` should only be visible when `Show excluded elements` is enabled.
