FROM --platform=linux/amd64 ubuntu:latest
RUN apt update && apt install -y \
    nasm \
    binutils \
    gcc \
    gdb \
    make \
    gcc-multilib \
    neofetch

RUN groupadd -g 999 llp && useradd -r -u 999 -g llp llp

USER llp
