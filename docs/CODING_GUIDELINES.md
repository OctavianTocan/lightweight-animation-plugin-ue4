# Coding Guidelines

## Core Principles

Code serves people, not machines. Write for the developer reading your code six months from now. Make their job easy.

## Function Design

### Single Responsibility

Each function does one thing, does it well, and does only that. If you can describe it with "and," split it.

Use the "one level of abstraction" rule. All statements should be at the same level of detail. Don't mix high-level logic with low-level implementation details.

Keep functions small. Aim for 5-10 lines. Never exceed 20 lines. Short functions are easier to understand, test, and maintain.

### The Stepdown Rule

Arrange functions so each is followed by calls at the next abstraction level. Reading the file should feel like descending through levels of detail. High-level intent appears first, then implementation details below.

### Parameter Discipline

Minimize parameters. Zero is ideal, one is good, two is acceptable. Three is the maximum. Don't use flags or boolean parameters. If several arguments belong together, wrap them in an object.

## Code Organization

### Separation of Concerns

Organize code into layers:

- **Lookup/Search**: Finding or locating entities.
- **Extraction**: Processing and transforming data.
- **Persistence**: Saving, I/O, and side effects.
- **Orchestration**: Coordinating multiple helpers.

Each layer should be independently understandable.

### Isolating Side Effects

Group side-effecting operations (I/O, editor access, notifications, logging). Keep pure functions separate. Make side effects explicit and localized.

Avoid functions that modify state AND return a value. Follow Command-Query Separation: do one or the other, not both.

### Visibility and Scope

Default to private or internal scope. Make public only when necessary for reuse. Reduces coupling and clarifies intent.

### Backward Compatibility

Don't break existing APIs unnecessarily. Create new focused methods alongside existing ones. Allows gradual migration.

## Naming

### Clear, Consistent Names

Names indicate purpose and scope. Follow patterns:

- `Get*`: Returns data without side effects.
- `Find*`: Searches for entities.
- `Save*`: Persists data.
- `On*`: Event handlers.

Good names reduce the need for comments. Avoid ambiguous or overly generic names.

## Dependencies

### Make Them Explicit

Function signatures should show what a function needs. Avoid hidden dependencies or global state access. Clear dependencies make code flow easier to follow and easier to refactor.

### Prefer Composition

Build complex behavior from simple, composable pieces. Each piece should be independently valuable. Enables reuse and flexibility.

## Testing and Maintenance

### Design for Testability

Small, focused functions are easier to test independently. Separate concerns enable unit testing of each layer. Reduce mocking complexity by limiting dependencies.

Testable code is usually better-designed code.

### Keep SDKs Current

Ensure you're using the latest version of any SDK before writing code. Triple-check documentation for all APIs. Prevents integration issues and ensures compatibility.

## Documentation

### Doxygen Comments

Document every function with Doxygen-style comments. Even simple internal functions need a one-line `@brief` and `@param`/`@return` tags.

Start with a standalone `@brief` sentence in present tense, followed by detailed paragraphs if needed.

Describe parameters with `@param` tags in signature order. Note roles, constraints, and defaults. Detail return values via `@return` or `@retval`. Tag exceptions with `@throws` and specific triggers.

### Minimize Comments

Write self-explanatory code first. Comments are a failure to make code clear. Don't comment what the code obviously states.

When comments are necessary, explain intent and context, not implementation.

## Quality Checklist

Before committing:

- [ ] Functions are small (5-20 lines max).
- [ ] One responsibility per function.
- [ ] Single abstraction level throughout.
- [ ] Minimal parameters (≤3).
- [ ] Clear, consistent naming.
- [ ] Side effects isolated and explicit.
- [ ] Private by default, public by need.
- [ ] Every public function documented.
- [ ] Code reads like prose, top-down flow.
- [ ] No redundant comments.

## Why These Rules Matter

Clarity beats cleverness. Code is read far more often than it's written. Invest in readability. Evidence beats opinion. Build on proven patterns. Action beats analysis. Understanding without implementation is useless.

Respect your reader's time and intelligence.
