# Jacks or Better Video Poker

A terminal-based Jacks or Better video poker simulation written in C++, developed as a side project while working through **Programming: Principles and Practice Using C++ (3rd ed.)** by Bjarne Stroustrup

## About

This project applies concepts from PPP3 in a practical context, - structs, pass-by-reference, standard library containers, algorithm, and random number generation. It is intentionally kept simple and idiomatic, prioritizing clarity over optimization. 

## Gameplay

- Player starts with 10 credits
- Each hand costs 1 credit
- Hands are scored according to standard Jacks or Better pay table:

| Hand | Payout |
|---|---|
| Royal Flush | 800 |
| Straight Flush | 50 |
| Four of a Kind | 25 |
| Full House | 9 |
| Flush | 6 |
| Straight | 4 |
| Three of a Kind | 3 |
| Two Pair | 2 |
| Jacks or Better | 1 |
| All Others | 0 |

## Build

Requires CMake 3.16+ and a C++20-compatible compiler (AppleClang 21+ on macOS).

```bash
cmake -S . -B build
cmake --build build
```

## Run

```bash
./build/tpoker
```

## Roadmap

- [ ] Hold mechanic - allow player to hold cards before the draw
- [ ] Draw phase - replace discarded cards from remaining deck
- [ ] Persistent high score / credit tracking
- [ ] Refactor `Card` strcut to a full class (post PPP3 Ch. 9)
- [ ] Cross-platform audio via `miniaudio`

## Reference

Stroustrup, Bjarne. *Programming: Principles and Practice Using C++*. 3rd ed. Addison-Wesley, 2024. 
