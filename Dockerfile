# ---- Stage 1: Build ----
FROM ubuntu:24.04 AS builder

RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential cmake pkg-config libssl-dev git ca-certificates python3 \
    protobuf-compiler protobuf-compiler-grpc libprotobuf-dev libgrpc++-dev libgrpc-dev \
    && rm -rf /var/lib/apt/lists/*

RUN git clone -b releases/stable https://github.com/mongodb/mongo-cxx-driver.git /tmp/mongo-cxx-driver \
    && cd /tmp/mongo-cxx-driver/build \
    && cmake .. -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_STANDARD=17 -DCMAKE_INSTALL_PREFIX=/opt/mongo-cxx-driver \
    && cmake --build . --parallel $(nproc) \
    && cmake --build . --target install \
    && rm -rf /tmp/mongo-cxx-driver

WORKDIR /app
COPY . .

RUN cmake -B build -DCMAKE_PREFIX_PATH=/opt/mongo-cxx-driver -DCMAKE_BUILD_TYPE=Release \
    && cmake --build build --target blog_server --parallel $(nproc)

# ---- Stage 2: Runtime ----
FROM ubuntu:24.04

RUN apt-get update && apt-get install -y --no-install-recommends \
    ca-certificates libprotobuf-dev libgrpc++-dev libgrpc-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY --from=builder /opt/mongo-cxx-driver /opt/mongo-cxx-driver
COPY --from=builder /app/build/blog_server /app/blog_server

ENV LD_LIBRARY_PATH=/opt/mongo-cxx-driver/lib

EXPOSE 50051
CMD ["stdbuf", "-oL", "./blog_server"]
