# Public pull-request gate

The public repository uses a root-layout ROM gate. It validates the proposed
pull-request merge tree by rebuilding the US, JP and EU (European English)
ROMs in three parallel jobs. Each job requires the exact checksum acceptance
line for its version:

```text
build/pokestadiumgs-us.z64: OK
```

## Baseline image

`rebuild-baseline-image.yml` builds the gate image from `ci/Dockerfile.hosted`
on a GitHub-hosted ubuntu runner and pushes it to the private
`ghcr.io/team-hippodrome/pokestadiumgs-ci:latest` package. The gate and
`refresh-coverage.yml` pull it from there. The image contains the retail ROM,
so the package must stay private. The JP and EU jobs use separate images,
tagged `jp` and `eu`, because `build/` is shared between versions.

The rebuild workflow reads the retail ROMs from the private
`ghcr.io/team-hippodrome/pokestadiumgs-baserom` package, tagged `us`, `jp` and
`eu`. Someone with write access to that package uploads each ROM once:

```bash
# In an empty directory holding the ROM as baserom.z64; jp shown here.
printf 'FROM scratch\nCOPY baserom.z64 /baserom.z64\n' > Dockerfile
docker build --platform linux/amd64 -t ghcr.io/team-hippodrome/pokestadiumgs-baserom:jp .
docker push ghcr.io/team-hippodrome/pokestadiumgs-baserom:jp
```

Then run **Actions → Rebuild CI baseline image → Run workflow**. While a JP or
EU image does not exist, that version's job passes with a "ROM not checked"
warning. A missing US image fails the gate.

To build the same image on a local Mac instead, use a clean public checkout.
Keep the retail ROM outside Git and either place a local ignored copy at
`baseroms/us/baserom.z64` or provide it through the environment:

```bash
POKESTADIUMGS_BASEROM=/private/path/baserom.z64 ci/build-baseline.sh
```

The resulting image is local-only:

```text
gs-decomp-agent-pokestadiumgs:latest
```

## Gate behavior

`VERSION=us|jp|eu ci/gate-pr.sh <checkout>` (default `us`) mounts the checkout read-only into a disposable
`linux/amd64` container on the GitHub-hosted runner. The container has no
network, no Docker socket, and no repository write access. It overlays the
PR's tracked `src`, `include`, `tools`, `lib`, `linker_scripts`, `yamls`, and
`Makefile`, then runs the complete root build and checksum comparison.

The image must be rebuilt when the Python requirements or baseline build
inputs change. A YAML change is re-extracted inside the disposable gate
container.

## Contributor approval

The workflow uses `pull_request`, read-only contents permission, and no
secrets. Configure the public repository's Actions setting to **Require
approval for all external contributors**. Owners and collaborators can then
run automatically; external fork pull requests remain awaiting maintainer
approval until the proposed workflow and code have been reviewed.

For an external PR that needs a maintainer-triggered run, use
**Actions → Public PR ROM Gate → Run workflow** on `master` and provide its PR
number. The workflow checks GitHub's `refs/pull/<number>/merge` ref. Leave the
PR number empty to validate a same-repository branch or SHA instead.

Do not use a skipped trust-conditional job as the required check: GitHub treats
skipped conditional jobs as successful. Require the unique
`Public PR ROM Gate / Validate ROM against master` check only after the
workflow has produced its first successful result.

## Coverage and merging

`ci/update_coverage.py` renders the root-layout coverage snapshot from tracked
`src/` pragmas without needing the ROM. The PR workflow publishes the proposed
snapshot as an artifact.

Maintainers merge PRs after the required ROM gate passes. No repository workflow
enables auto-merge or merges a PR. `pr-integration.yml` still posts sanitized
diagnostics for failed gates on trusted, same-repository PRs.

For wider changes, check that the gate passed against current `master` before
merging. `keep-open-prs-current.yml` updates eligible PR branches, but branch
protection does not require the branch to be up to date at merge time.

`refresh-coverage.yml` checks `master` for coverage changes and opens or updates a
separate report-only PR when needed. That PR must pass the same ROM gate and is
merged by a maintainer.

The GitHub App credentials (`PUBLIC_CI_APP_ID` and
`PUBLIC_CI_APP_PRIVATE_KEY`) are still used by the failure-reporting,
coverage-refresh, and branch-update workflows. The ROM gate must never receive
write permissions while running PR-controlled code.

GitHub's **Allow auto-merge** repository setting is separate from the workflows.
Turn it off in **Settings → General → Pull Requests** if maintainers should not
be able to opt individual PRs into GitHub's native auto-merge.
