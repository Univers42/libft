# libft showcase

Six small programs, one per area of the library, each recorded on macOS 27
(Apple Silicon) with [vhs](https://github.com/charmbracelet/vhs). Every demo
has three artifacts in `media/`: an MP4, a GIF, and a PNG of the last frame.

```sh
make -C showcase            # build the demos against build/lib/libft.a
make -C showcase run-sorts  # run one in your terminal
make -C showcase media      # re-record everything (brew install vhs)
```

| Demo | Shows | Files |
|---|---|---|
| `render` | banners, boxes, notifications, code block, diff, table, bar graph, timeline, menu, typewriter, spinner | [mp4](media/render.mp4) · [gif](media/render.gif) · [png](media/render.png) |
| `printf` | 14 `ft_printf` conversions next to libc's `printf`, compared byte for byte | [mp4](media/printf.mp4) · [gif](media/printf.gif) · [png](media/printf.png) |
| `sorts` | 12 sorting algorithms on the same 30 000 ints, each result checked in order, timed, log-scale bars | [mp4](media/sorts.mp4) · [gif](media/sorts.gif) · [png](media/sorts.png) |
| `structures` | `t_vec` (1 000 000 pushes), `t_hash` (word counts), `t_queue` (FIFO) | [mp4](media/structures.mp4) · [gif](media/structures.gif) · [png](media/structures.png) |
| `signals` | `ft_sigabbrev` over this platform's signal numbers | [mp4](media/signals.mp4) · [gif](media/signals.gif) · [png](media/signals.png) |
| `allocator` | `ft_malloc`'s tiny / small / large zones through `show_alloc_mem`, across realloc and free | [mp4](media/allocator.mp4) · [gif](media/allocator.gif) · [png](media/allocator.png) |

## render

![render](media/render.gif)

## printf

![printf](media/printf.gif)

## sorts

![sorts](media/sorts.gif)

Times are from one run on one machine. They show the gap between algorithm
families (O(n log n), counting, O(n²)), not a benchmark; `tests/bench.sh` is
the benchmark.

## structures

![structures](media/structures.gif)

## signals

![signals](media/signals.gif)

The numbers are Darwin's. On Linux the same table maps SIGUSR1 to 10, SIGCHLD
to 17 and SIGIO to 29.

## allocator

![allocator](media/allocator.gif)

Addresses differ on every run (ASLR).

## What the demos do not cover

`ft_printf` has no `%f` or `%o` conversion, so those are absent from the
printf table. The `ctype`, `wctype`, `string`, `termcap`, `ipc` (beyond
signals) and `math` modules have no demo here; `tests/units/` covers them.
