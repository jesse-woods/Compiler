
# C99 Compiler — Implementation Backlog

## General
- [ ] Change error messages from printf to fprintf and write messages to stderr.
## Lexer
- [x] Expand C89 keyword table to include all 37 C99 keywords.
- [ ] Verify support for single-line `//` comments.
- [ ] Implement remaining C99 literal formats.

## Parser — Revisions
- [x] Update `is_type_specifier()` for C99 types.
- [x] Add `restrict` to `is_type_qualifier()`.
- [x] Implement `is_function_specifier()` for `inline`.
- [ ] Refactor declaration-specifier parsing into a reusable `is_valid_declaration_specifiers()` that does not consume identifiers.
- [ ] Remove ordering restrictions on declaration specifiers.
- [ ] Move responsibility for identifier consumption into `is_declarator()`.
- [ ] Implement full C99 declarator grammar.
- [ ] Revisit function header parsing to accommodate full declarator grammar.
- [ ] Implement abstract declarators.
- [ ] Support unnamed parameters in function prototypes.
## Parser — Deferred Implementations
- [ ] Replace temporary integer-only expression validation with full expression parsing.
- [ ] Implement `goto` with identifier validation.
- [ ] Handle typedef-name recognition.
- [ ] Eliminate direct left recursion when implementing declarator and postfix expression productions.

## Semantic Analysis
- [ ] Validate legal combinations of declaration specifiers.
- [ ] Validate `break` and `continue` placement.
- [ ] Validate return expressions against function return types.
- [ ] Implement scope and symbol table management.

## Memory Management
- [x] Implement arena allocator.
- [x] Implement allocation alignment.
- [x] Implement checkpoint and rollback functionality.
- [x] Implement arena reset and destruction.
- [ ] Write arena allocator unit tests.
- [ ] Integrate arena allocation into the parser.

## Abstract Syntax Tree (AST)
- [ ] Define AST node types.
- [ ] Define translation unit node.
- [ ] Define function definition node.
- [ ] Define compound statement node.
- [ ] Define return statement node.
- [ ] Define integer constant expression node.
- [ ] Construct AST nodes during parsing.
- [ ] Integrate arena checkpoints with parser backtracking.
- [ ] Implement AST printing for debugging.
- [ ] Write AST construction tests.

## Code Generation — x86-64
- [ ] Implement assembly file emission.
- [ ] Implement function label generation.
- [ ] Implement integer constant emission.
- [ ] Implement return statement emission.
- [ ] Follow System V AMD64 calling convention.
- [ ] Assemble and link generated assembly.
- [ ] Verify executable exit status.

## Code Generation — Deferred
- [ ] Evaluate QBE as an intermediate backend.
- [ ] Implement arithmetic expression generation.
- [ ] Implement local variable storage.
- [ ] Implement control flow.
- [ ] Implement function calls.

## Current Milestone

Generate a working x86-64 executable from:

`int main() { return 42; }`
