# syntax=docker.io/docker/dockerfile:1
# check=error=true

#
# Dockerfile
# RVO2 Library
#
# SPDX-FileCopyrightText: 2008 University of North Carolina at Chapel Hill
# SPDX-License-Identifier: Apache-2.0
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     https://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.
#
# Please send all bug reports to <geom@cs.unc.edu>.
#
# The authors may be contacted via:
#
# Jur van den Berg, Stephen J. Guy, Jamie Snape, Ming C. Lin, Dinesh Manocha
# Dept. of Computer Science
# 201 S. Columbia St.
# Frederick P. Brooks, Jr. Computer Science Bldg.
# Chapel Hill, N.C. 27599-3175
# United States of America
#
# <https://gamma.cs.unc.edu/RVO2/>
#

FROM ubuntu:26.04
ARG TARGETARCH
LABEL org.opencontainers.image.authors="Jur van den Berg, Stephen J. Guy, Jamie Snape, Ming C. Lin, Dinesh Manocha"
LABEL org.opencontainers.image.base.name="docker.io/library/ubuntu:26.04"
LABEL org.opencontainers.image.description="Optimal Reciprocal Collision Avoidance"
LABEL org.opencontainers.image.licenses="Apache-2.0"
LABEL org.opencontainers.image.source="https://github.com/snape/RVO2/"
LABEL org.opencontainers.image.title="RVO2 Library"
LABEL org.opencontainers.image.url="https://gamma.cs.unc.edu/RVO2/"
LABEL org.opencontainers.image.vendor="University of North Carolina at Chapel Hill"
LABEL org.opencontainers.image.version="2.0.3"
ENV LANG=C.UTF-8
ENV LOGNAME=root
ENV USER=root
SHELL ["/bin/bash", "-o", "pipefail", "-c"]
# hadolint ignore=DL3008,DL3013
RUN export DEBIAN_FRONTEND=noninteractive \
  && apt-get update -qq \
  && apt-get install --no-install-recommends -o Dpkg::Use-Pty=0 -qy \
    ca-certificates \
    clang-22 \
    clang-format-22 \
    clang-tidy-22 \
    clang-tools-22 \
    cmake \
    codespell \
    cppcheck \
    cpplint \
    curl \
    dirmngr \
    doxygen \
    dpkg-dev \
    file \
    g++ \
    gdb \
    git \
    gnupg \
    gcovr \
    graphviz \
    iwyu \
    lldb \
    make \
    markdownlint \
    meson \
    nano \
    netbase \
    ninja-build \
    openssh-client \
    pkgconf \
    pipx \
    python3 \
    python3-click \
    python3-dateutil \
    python3-docopt \
    python3-jsonschema \
    python3-pathspec \
    python3-pip \
    python3-pygments \
    python3-pykwalify \
    python3-requests \
    python3-ruamel.yaml \
    python3-venv \
    reuse \
    shellcheck \
    strace \
    sudo \
    valgrind \
    yamllint \
  && rm -rf /var/lib/apt/lists/* \
  && update-alternatives --install /usr/bin/clang clang /usr/bin/clang-22 100 \
    --slave /usr/bin/clang++ clang++ /usr/bin/clang++-22 \
  && update-alternatives --install /usr/bin/clang-format clang-format /usr/bin/clang-format-22 100 \
  && update-alternatives --install /usr/bin/clang-tidy clang-tidy /usr/bin/clang-tidy-22 100 \
    --slave /usr/bin/clang-apply-replacements clang-apply-replacements /usr/bin/clang-apply-replacements-22 \
    --slave /usr/bin/run-clang-tidy run-clang-tidy /usr/bin/run-clang-tidy-22 \
  && update-alternatives --install /usr/bin/scan-build scan-build /usr/bin/scan-build-22 100 \
  && curl -fsSLO \
    https://github.com/bazelbuild/bazelisk/releases/latest/download/bazelisk-${TARGETARCH:-amd64}.deb \
  && dpkg -i bazelisk-${TARGETARCH:-amd64}.deb \
  && rm -rf bazelisk-${TARGETARCH:-amd64}.deb \
  && curl -fsSL \
    https://github.com/bazelbuild/buildtools/releases/latest/download/buildifier-linux-${TARGETARCH:-amd64} \
    -o /usr/local/bin/buildifier \
  && curl -fsSL \
    https://github.com/bazelbuild/buildtools/releases/latest/download/buildozer-linux-${TARGETARCH:-amd64} \
    -o /usr/local/bin/buildozer \
  && curl -fsSL \
    "https://github.com/hadolint/hadolint/releases/latest/download/hadolint-linux-$([ "${TARGETARCH:-amd64}" = "arm64" ] && echo arm64 || echo x86_64)" \
    -o /usr/local/bin/hadolint \
  && chmod +x \
    /usr/local/bin/buildifier \
    /usr/local/bin/buildozer \
    /usr/local/bin/hadolint \
  && curl -fsSL \
    https://raw.githubusercontent.com/rhysd/actionlint/main/scripts/download-actionlint.bash \
    | bash -s -- '' /usr/local/bin \
  && pipx install --global \
    cffconvert \
    check-jsonschema \
    gersemi \
    lizard \
    pre-commit \
  && echo "ubuntu ALL=(root) NOPASSWD:ALL" > /etc/sudoers.d/ubuntu \
  && chmod 0440 /etc/sudoers.d/ubuntu
ENV LOGNAME=ubuntu
ENV SHELL=/bin/bash
ENV USER=ubuntu
# hadolint ignore=DL3066
USER ubuntu
WORKDIR /workspace
