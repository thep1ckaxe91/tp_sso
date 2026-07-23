FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y \
    clang \
    libc++-dev \
    libc++abi-dev \
    cmake \
    make \
    git \
    python3 \
    python3-pip \
    python3-venv \
    gdb \
    && rm -rf /var/lib/apt/lists/*

RUN python3 -m venv /opt/venv
ENV PATH="/opt/venv/bin:$PATH"
RUN pip install conan

ARG UID=1000
ARG GID=1000
RUN groupadd -g ${GID} devuser || true
RUN getent passwd ${UID} || useradd -u ${UID} -g ${GID} -m -s /bin/bash devuser

USER ${UID}:${GID}
WORKDIR /workspace
