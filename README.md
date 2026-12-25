# malcolm

> *"We've traced the call... it's coming from inside the house."*

A **Man-in-the-middle ARP spoofing tool** written in C for Linux, using raw `AF_PACKET` sockets.

## Features

- ARP packet crafting with strict MAC/IP parsing
- Periodic and on-demand forged ARP replies to poison the target's ARP cache
- Bidirectional poisoning mode (`src → dest` and `dest → src`)
- Multithreaded architecture: dedicated sender and listener threads
- Verbose mode with timestamped logs of sent and failed packets

## Build

```bash
make
```

## Usage

```bash
malcolm <src_ip> <src_mac> <dest_ip> <dest_mac> [-h] [-v] [-b]
```

Before running an attack, choose how redirected traffic should be handled:

```bash
make forward    # enable IP forwarding — traffic flows through transparently (MITM)
make blackhole  # disable IP forwarding — traffic is dropped (cuts the victim's connection)
```

### Options

| Flag | Long option       | Description                   |
|------|-------------------|-------------------------------|
| `-h` | `--help`          | show the help message         |
| `-v` | `--verbose`       | enable verbose output         |
| `-b` | `--bidirectional` | enable bidirectional spoofing |

## How it works

1. **ARP sender** — periodically sends forged ARP replies to poison the ARP cache of the target(s).
2. **ARP listener** — intercepts ARP requests on the network to stay in sync with cache timeouts.

> `malcolm` only handles the ARP poisoning — to inspect the redirected traffic, use a packet analyzer such as `tcpdump` or `Wireshark` on the attacker's interface.

## Resources

### Man-in-the-middle (MITM)
- 📖 [Man-in-the-middle attack](https://en.wikipedia.org/wiki/Man-in-the-middle_attack)
- 📖 [ARP spoofing](https://en.wikipedia.org/wiki/ARP_spoofing)

### Address Resolution Protocol (ARP)
- 📖 [Address Resolution Protocol - ARP](https://www.geeksforgeeks.org/computer-networks/arp-protocol/)
- 📖 [Address Resolution Protocol](https://en.wikipedia.org/wiki/Address_Resolution_Protocol)
- 📖 [Traditional ARP](https://www.practicalnetworking.net/series/arp/traditional-arp/)
- 📖 [ARP cache](https://en.wikipedia.org/wiki/ARP_cache)

### Networking fundamentals
- 📖 [What is the Difference Between MAC Address and IP Address?](https://www.qsfptek.com/qt-news/differences-you-should-know-between-mac-address-and-ip-address.html)
- 📖 [What's a network interface?](https://jvns.ca/blog/2017/09/03/network-interfaces/)
- 📖 [Sockets & Networking](https://web.mit.edu/6.005/www/fa16/classes/21-sockets-networking/)

## Disclaimer

This project was built for educational purposes. Use it only on networks you own or have explicit permission to test.
