# Contributing Guidelines

Thank you for contributing!  

To keep a clean and maintainable history, please follow these rules:

---

## Commit Messages

We use **custom commit prefixes**. Every commit message must start with one of the following type

| Prefix      | Meaning                                   | Example                                        |
|-------------|-------------------------------------------|------------------------------------------------|
| `feat:`     | Add a feature                            | `feat: adding /login enpoint`            |
| `fix:`      | Fix a bug                                | `fix: correct null pointer in login`           |
| `docs:`     | Documentation changes                    | `docs: update installation guide in README`    |
| `del:`      | Delete code, files, or dependencies      | `del: remove deprecated auth service`          |
| `style:`    | Style changes (formatting, linting, UI)  | `style: reformat button spacing`               |
| `test:`     | Add or update tests                      | `test: add JWT validation unit tests`          |
| `build:`    | Build system or dependency updates       | `build: update Dockerfile with new base image` |
| `merge:`    | Merge commits                            | `merge: branch dev into master after review`   |
| `perf:`     | Performance improvements                 | `perf: optimize database query execution`      |
| `refactor:` | Refactoring code (no new feature/fix)    | `refactor: simplify user validation logic`     |

**Commit rules:**

- Always start with the correct prefix.  

- Keep subject lines under **72 characters**.  

- Use **present tense** (“fix bug” not “fixed bug”).  

- Add a description in the body if needed.  

---

## Branch Protection Rules

- **Never push directly to `master`.**  

  - `master` = production-ready code only.  

- `dev` is the **integration branch**.  

- Feature/fix branches must be merged into `dev`.  

- Only maintainers merge `dev` → `master`.  

---

## Branch Naming Convention

Branches must follow this pattern:  


| Prefix       | Meaning                  | Example                  |
|--|--|--|
| `feat/`      | New feature              | `feat/user-login`        |
| `fix/`       | Bug fix                  | `fix/token-refresh`      |
| `docs/`      | Documentation            | `docs/contributing`      |
| `style/`     | Code style changes       | `style/ui-cleanup`       |
| `test/`      | Testing                  | `test/payment-service`   |
| `build/`     | Build/dependency changes | `build/docker-config`    |
| `perf/`      | Performance improvements | `perf/db-queries`        |
| `refactor/`  | Refactor code            | `refactor/auth-service`  |
| `del/`       | Remove code/files        | `del/legacy-api`         |
  
---

## Contribution example

1. Create a branch from `dev`:  

```
git checkout dev
git pull origin dev
git checkout -b feat/user-login
```


2. Commit with the correct prefix:

   `git commit -m "feat:adding-Jwt-auth"`

3. Push your branch

   `git push origin feat/user-login`

4. Open a PR to merge into `dev`
