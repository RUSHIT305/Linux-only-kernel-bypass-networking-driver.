/* xdp_prog_kern.c - minimal XDP program that redirects packets to AF_XDP (xsk_map)
 *
 * Build: clang -O2 -target bpf -c xdp_prog_kern.c -o xdp_prog_kern.o
 *
 * Note: This is a tiny example. Real programs usually use libbpf and stronger
 * checks. The user-space program will create and use an xsk_map with matching queue id.
 */
#include <linux/bpf.h>
#include <bpf/bpf_helpers.h>
#include <linux/if_ether.h>
#include <linux/ip.h>

struct {
    __uint(type, BPF_MAP_TYPE_XSKMAP);
    __uint(max_entries, 64);
    __type(key, __u32);
    __type(value, __u32);
} xsk_map SEC(".maps");

SEC("xdp")
int xdp_redirect_to_userspace(struct xdp_md *ctx)
{
    void *data = (void *)(long)ctx->data;
    void *data_end = (void *)(long)ctx->data_end;
    struct ethhdr *eth = data;
    if (data + sizeof(*eth) > data_end)
        return XDP_PASS;

    // For demonstration, redirect all packets to queue 0 (key 0).
    // In real apps, choose queue based on RSS/TCP/flow hash.
    int idx = 0;
    int ret = bpf_redirect_map(&xsk_map, idx, 0);
    return ret;
}

char _license[] SEC("license") = "GPL";
