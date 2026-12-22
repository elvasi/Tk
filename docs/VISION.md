# Tk vision

Tk exists for one reason: code is now written and read by AI as much as by
humans, and every token, megabyte, and watt costs something.

## Goals

1. **Run everywhere.** Priority platforms: Windows, macOS, Linux, Android,
   iOS, then ChromeOS, FreeBSD, OpenBSD, NetBSD, and illumos — the top 10
   operating systems people and servers actually use. One Tk program, every
   platform, no rewrites.
2. **Easy for AI.** One canonical compact spelling per concept, stable token
   IDs, deterministic formatting, exhaustive `match`, and errors that say
   exactly where and what. Easy to read, write, learn, and understand — for
   AI first, humans always.
3. **Compact.** Fewer tokens than equivalent Rust, Python, or Ruby programs,
   measured by benchmark, not claimed by slogan.
4. **Efficient.** Native ahead-of-time compilation, a small runtime, no
   garbage-collector pauses, and predictable memory. Less memory, less
   power, better performance.
5. **Independent.** Tk compiles Tk. No permanent dependence on C, GCC, or
   any host language.
6. **Consoles too.** Xbox, PlayStation and Nintendo are target platforms, after the main OSes. Consoles need official dev kits and platform approval, so this is a later stage.
7. **Its own OS, last.** After running on everyone else's systems, Tk runs
   its own operating system — kernel, drivers, and AI written in Tk. The OS
   has no name yet; naming it is elvasi's choice.

## Honest position

Rust is fast and mature. Python and Ruby are easy and everywhere. No
language beats all three on every axis today, and Tk does not yet. The bet
is narrower and testable: for AI-written code, a canonical compact language
with native performance and a tiny runtime can win on total cost — tokens
to write it, memory to run it, power to keep it running.

Every goal above needs a benchmark or a platform test before it is claimed
as achieved. Until then, this document is direction, not advertising.

