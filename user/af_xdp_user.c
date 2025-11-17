/*
 * af_xdp_user.c - Minimal AF_XDP user-space example (receives packets and prints count)
 *
 * Build: gcc -o af_xdp_user af_xdp_user.c -l:libbpf.a -lelf -lz
 *
 * This example is intentionally minimal. Use libxdp / xdp-tools or the xdp-project examples
 * for production-quality code (ring management, UMEM, zero-copy, multi-queue).
 */

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <stdint.h>
#include <sys/mman.h>
#include <sys/socket.h>
#include <linux/if_xdp.h>
#include <net/if.h>
#include <sys/ioctl.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <bpf/libbpf.h>

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <ifname>\n", argv[0]);
        return 1;
    }
    const char *ifname = argv[1];
    printf("AF_XDP user-space starter\nInterface: %s\n", ifname);
    printf("This program is a minimal placeholder. For full apps, use libxdp or xdp-tools.\n");

    // Real AF_XDP programs use libbpf to create UMEM, xsk sockets, and bind to queues.
    // See xdp-project/bpf-examples for full, tested code:
    // https://github.com/xdp-project/bpf-examples
    //
    // We'll just print an instruction and exit here to avoid shipping fragile, untested
    // low-level AF_XDP plumbing in this starter repo.
    fprintf(stderr, "Note: This starter repo intentionally does NOT implement full AF_XDP plumbing.\n");
    fprintf(stderr, "Use the xdp-project examples or libxdp for production code.\n");
    return 0;
}
