# syntax=docker/dockerfile:1
# Builds LoA-Pandaria-Playerbots (MoP 5.4.8) from this repo's source.
# Used by docker-compose.yml; setup steps are in docker/README.md.

############################ build stage ############################
FROM ubuntu:24.04 AS build
ARG BUILD_JOBS=4
ENV DEBIAN_FRONTEND=noninteractive

# Same dependency set the repo's own Linux CI uses (Ubuntu 24.04 ships GCC 13, Boost 1.83, OpenSSL 3.0).
RUN apt-get update && apt-get install -y --no-install-recommends \
        build-essential cmake git ca-certificates \
        libboost-all-dev libreadline-dev libbz2-dev zlib1g-dev \
        libssl-dev libmysqlclient-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /src
COPY . /src

# Configure like .github/workflows/linux-x86_64.yml, but install under /opt/wow.
# TOOLS=1 also builds mapextractor / vmap4extractor / vmap4assembler / mmaps_generator.
RUN mkdir bin && cd bin \
    && cmake ../ -DTOOLS=1 -DELUNA=0 -DBUILD_DEPLOY=0 \
         -DCMAKE_INSTALL_PREFIX=/opt/wow \
         -DCMAKE_C_FLAGS="-fno-strict-aliasing" \
         -DCMAKE_CXX_FLAGS="-fno-strict-aliasing" \
    && make -j"${BUILD_JOBS}" \
    && make install

# Default configs (playerbots.conf.dist is not installed by cmake, so copy it by hand).
RUN mkdir -p /opt/wow/etc \
    && cp src/server/authserver/authserver.conf.dist \
          src/server/worldserver/worldserver.conf.dist \
          modules/mod_playerbots/config/playerbots.conf.dist \
          /opt/wow/etc/

# Collect every shared library the binaries need, so the runtime image needs no guesswork.
RUN mkdir -p /opt/wow/deplibs \
    && for b in /opt/wow/bin/*; do ldd "$b" 2>/dev/null; done \
       | awk '/=> \//{print $3}' | sort -u \
       | grep -Ev '/(libc|libm|libdl|librt|libpthread)\.so|/ld-linux' \
       | xargs -I{} cp -L {} /opt/wow/deplibs/

############################ runtime stage ############################
FROM ubuntu:24.04
ENV DEBIAN_FRONTEND=noninteractive
RUN apt-get update && apt-get install -y --no-install-recommends tzdata \
    && rm -rf /var/lib/apt/lists/*

COPY --from=build /opt/wow /opt/wow
RUN cp -n /opt/wow/deplibs/* /usr/local/lib/ && ldconfig

COPY docker/entrypoint.sh /usr/local/bin/entrypoint.sh
COPY docker/extract.sh    /usr/local/bin/extract.sh
RUN sed -i 's/\r$//' /usr/local/bin/entrypoint.sh /usr/local/bin/extract.sh \
    && chmod +x /usr/local/bin/entrypoint.sh /usr/local/bin/extract.sh

ENV PATH="/opt/wow/bin:${PATH}"
WORKDIR /opt/wow/bin
ENTRYPOINT ["/usr/local/bin/entrypoint.sh"]
