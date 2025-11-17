.PHONY: all clean

all:
	@echo "Building eBPF object (requires clang)"
	cd xdp && clang -O2 -target bpf -c xdp_prog_kern.c -o xdp_prog_kern.o || true
	@echo "User-space program is a placeholder (no build required). See README."

clean:
	rm -f xdp/xdp_prog_kern.o
