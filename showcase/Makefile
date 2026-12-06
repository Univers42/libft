# libft showcase: small programs that exercise each module, and the vhs tapes
# that record them into media/ (MP4 + GIF video, PNG screenshot per demo).
#
#   make            build the demo binaries against ../build/lib/libft.a
#   make media      re-record every tape (needs vhs: brew install vhs)
#   make run-<name> run one demo in this terminal

DEMOS   := render printf sorts structures signals allocator
LIBFT   := ../build/lib/libft.a
CC      ?= cc
CFLAGS  := -Wall -Wextra -Werror -O2 -I.. -I../include -pthread
BIN     := bin

all: $(addprefix $(BIN)/,$(DEMOS))

# Always re-run libft's own build (a no-op when up to date): it rewrites
# include/xalloc_config.h, which every libft build shares. After
# tests/run_tests.sh the header describes its libc archive, not
# build/lib/libft.a, and a demo compiled against it frees ft_malloc memory
# with libc free().
$(LIBFT): FORCE
	@$(MAKE) -s -C .. all >/dev/null

FORCE:

$(BIN)/%: src/%.c $(LIBFT)
	@mkdir -p $(BIN)
	$(CC) $(CFLAGS) -o $@ $< $(LIBFT) -lm

run-%: $(BIN)/%
	@./$<

media: all
	@command -v vhs >/dev/null || { echo "vhs not found (brew install vhs)"; exit 1; }
	@for d in $(DEMOS); do echo "recording $$d"; vhs tapes/$$d.tape || exit 1; done

clean:
	rm -rf $(BIN)

.PHONY: all media clean FORCE
