
# C99 Compiler — Implementation Backlog

## Lexer
- [x] Expand C89 keyword table to include all 37 C99 keywords.
- [ ] Verify support for single-line `//` comments.
- [ ] Implement remaining C99 literal formats.

## Parser — Revisions
- [ ] Update `is_type_specifier()` for C99 types.
- [ ] Add `restrict` to `is_type_qualifier()`.
- [ ] Implement `is_function_specifier()` for `inline`.
- [ ] Implement reusable `is_valid_declaration_specifiers()`.
- [ ] Remove unnecessary ordering restrictions on declaration specifiers.
- [ ] Revisit function header parsing to accommodate full declarator grammar.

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

## Current Milestone

Generate a working x86-64 executable from:

`int main() { return 42; }`
