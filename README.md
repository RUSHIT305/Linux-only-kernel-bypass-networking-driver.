# AF_XDP Kernel-Bypass Starter (Linux only)

This repository contains a **starter kernel-bypass networking package** for Linux (Ubuntu 22.04+). It uses **AF_XDP / XDP** to provide a high-performance user-space packet I/O path (commonly called "kernel-bypass" in practice because it avoids the regular kernel network stack hot path).

**Contents**
- `xdp/` — eBPF XDP program (kernel part) that redirects received packets to an AF_XDP socket
- `user/` — AF_XDP user-space program that receives and transmits packets via the AF_XDP socket
- `Makefile` — top-level convenience build targets

> NOTE: This is an educational starter project. Real production kernel-bypass solutions require careful tuning, NIC/driver support, and testing on your hardware.

---

## Quick overview

1. Build and load an XDP program that redirects packets from a net device into an AF_XDP socket queue.
2. Run the user-space AF_XDP program which attaches to that socket and polls for packets at high speed.
3. The user program can inspect, forward, drop, or re-inject packets — bypassing the regular kernel network stack.

This repo uses `libbpf`/`clang` to build the eBPF program and `libbpf`/`libxdp` helper APIs for the user-space AF_XDP socket program.

---

## Files & layout
```
xdp/
  xdp_prog_kern.c      - eBPF XDP program (redirect to AF_XDP)
  xdp_prog_kern.o      - compiled object (built by Make)
user/
  af_xdp_user.c        - AF_XDP user-space example (rx/tx echo/sample)
Makefile
README.md
```

---

## Requirements (Ubuntu 22.04+ recommended)
- Linux kernel with XDP & AF_XDP support (Linux 5.4+; AF_XDP matured by 4.18+). Verify with `uname -r` and kernel docs. (See docs: https://docs.kernel.org/networking/af_xdp.html). citeturn0search0
- `clang` and `llvm` (for compiling eBPF)
- `libbpf` (system or build from source)
- `gcc` (for user program)
- `iproute2`, `ip` tools
- `sudo` to attach XDP or set device flags

On Ubuntu you can install many dependencies quickly:
```bash
sudo apt update
sudo apt install -y build-essential clang llvm libelf-dev gcc-multilib libbpf-dev libbpfcc-dev iproute2
```

Note: depending on distribution you might need to build `libbpf` from source; see libbpf / bpf-examples documentation. citeturn0search2turn0search5

---

## Build & run (example)
1. Build:
```bash
make all
```
2. Identify your network device (e.g., `eth0` or `ens5`) — use a test VM to avoid disruption.
3. Load XDP program and run user app (example):
```bash
# replace NETDEV with your interface, e.g., ens3
sudo ip link set dev NETDEV xdp off   # clear any previous XDP first
sudo ./xdp/xdp_loader NETDEV xdp/xdp_prog_kern.o
# in another terminal
sudo ./user/af_xdp_user NETDEV
```
4. The user program will start receiving packets redirected from the XDP hook and print simple stats.

---

## Useful applications & use-cases
- **High-performance packet capture** and analysis (faster than pcap for many workloads). citeturn0search15
- **Cloud-native CNFs (Cloud-native Network Functions)** where networking functions must process high packet rates (e.g., L4 load balancers, DDoS filters). citeturn0search11
- **Packet filtering and forwarding** in user-space (fast in-path decisions without full kernel-stack traversal). citeturn0search13
- **DNS, anycast, or L7 edge components** — AF_XDP has shown performance improvements in real apps (eg. DNSdist). citeturn0search8
- **Packet generation and testing** when paired with frameworks like DPDK's AF_XDP PMD (bridging strategies). citeturn0search13turn0search3

---

## Advantages
- **Low latency & high throughput** — reduces kernel overhead for packet processing. citeturn0search15turn0search16
- **Works within Linux security model** — unlike fully detaching the NIC, AF_XDP integrates with kernel features and is safer to use in many cases. citeturn0search11
- **Easier deployment** than full DPDK in many environments — less invasive, leverages kernel drivers and XDP. citeturn0search4

---

## Limitations & important notes
- **Driver/NIC support matters.** Not all NIC drivers support all AF_XDP features (e.g., zero-copy). Check your NIC/driver. citeturn0search5
- **Not a magic replacement for DPDK.** AF_XDP sits between traditional kernel stack and complete user-space NIC access like DPDK. For some use-cases DPDK still provides higher flexibility/perf. citeturn0search1turn0search4
- **Requires privileges** to attach XDP to an interface; run in a VM for safety.
- **Production readiness** requires tuning, NUMA-aware design, lock-free rings, large packet buffers, and driver-specific configuration.

---

## References
- AF_XDP docs (Linux kernel docs). citeturn0search0
- DPDK AF_XDP PMD docs. citeturn0search13
- Intel AF_XDP Technology Guide. citeturn0search11
- DNSdist AF_XDP performance note. citeturn0search8
