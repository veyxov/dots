---
paths:
  - "**/*.cs"
  - "**/*.csproj"
  - "**/*.sql"
  - "**/*.rs"
---

# Backend code

- Treat build warnings as errors. Remove redundant usings and imports.
- Use request/query DTOs instead of long parameter lists.
- Use a constructor instead of a factory when the factory adds nothing.
- Group shared literals (event names, sources, error codes) in static classes or enums.
- API JSON: keep it minimal and nested (`delivered: {at, duration}`, `can: {cancel, refund}`), not flat prefixed fields. Return no body when the client needs none.
- External HTTP integrations: on failure, log one line with the request, response (secrets masked), status and error.
- Tests: write integration tests for business logic. During long runs, build after each step and run the full suite once at the end.
- Before committing, run `git status --short --ignored` to catch new source files that are being ignored.
