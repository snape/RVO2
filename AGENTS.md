<!--
AGENTS.md
RVO2 Library

SPDX-FileCopyrightText: 2008 University of North Carolina at Chapel Hill
SPDX-License-Identifier: Apache-2.0

Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at

    https://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.

Please send all bug reports to <geom@cs.unc.edu>.

The authors may be contacted via:

Jur van den Berg, Stephen J. Guy, Jamie Snape, Ming C. Lin, Dinesh Manocha
Dept. of Computer Science
201 S. Columbia St.
Frederick P. Brooks, Jr. Computer Science Bldg.
Chapel Hill, N.C. 27599-3175
United States of America

<https://gamma.cs.unc.edu/RVO2/>
-->

# AGENTS.md

RVO2 is a C++ library for Optimal Reciprocal Collision Avoidance (2D).

## Build and Test

- **Bazel:** `bazel test //...`
- **CMake:** `cmake -B _build && cmake --build _build && ctest --test-dir _build`
- **Meson:** `meson setup _build && meson test -C _build`

## Conventions

- Sign off all commits with the
  [Developer Certificate of Origin](https://developercertificate.org/)
  (`git commit -s`).
- Keep all build definitions (`BUILD.bazel`, `CMakeLists.txt`, `meson.build`,
  `meson.options`) in sync when adding, removing, or renaming files.
- Every new file must be [REUSE](https://reuse.software/) compliant
  (`Apache-2.0` SPDX header or `.license` sidecar).
- Update `QUALITY_DECLARATION.md` if changes affect version, dependencies, or
  quality-level claims.
- Before finishing, run `pre-commit run --all-files` (or check `buildifier`,
  `clang-format`, `clang-tidy`, `codespell`, `cpplint`, `gersemi`,
  `markdownlint`, `reuse lint`).
