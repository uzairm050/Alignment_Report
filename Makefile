# ============================================================
#  Makefile -- Sequence Alignment Algorithms (C)
# ============================================================

CC      = gcc
CFLAGS  = -Wall -Wextra -std=c99 -O2
SRCDIR  = alignment
BINDIR  = bin

# ── targets ─────────────────────────────────────────────────
NW_NAIVE = $(BINDIR)/nw_naive
NW_MEMO  = $(BINDIR)/nw_memo
NW_DP    = $(BINDIR)/nw_dp
SW_NAIVE = $(BINDIR)/sw_naive
SW_MEMO  = $(BINDIR)/sw_memo
SW_DP    = $(BINDIR)/sw_dp

ALL = $(NW_NAIVE) $(NW_MEMO) $(NW_DP) $(SW_NAIVE) $(SW_MEMO) $(SW_DP)

.PHONY: all clean run

all: $(BINDIR) $(ALL)
	@echo ""
	@echo "  Build complete. Run 'make run' to execute all algorithms."
	@echo ""

$(BINDIR):
	mkdir -p $(BINDIR)

# ── needleman-wunsch ─────────────────────────────────────────
$(NW_NAIVE): $(SRCDIR)/needleman-wunsch-alignment-naive-recursive.c
	$(CC) $(CFLAGS) $< -o $@

$(NW_MEMO): $(SRCDIR)/needleman-wunsch-alignment-top-down-memoization.c
	$(CC) $(CFLAGS) $< -o $@

$(NW_DP): $(SRCDIR)/needleman-wunsch-alignment-bottom-up-tabulation.c
	$(CC) $(CFLAGS) $< -o $@

# ── smith-waterman ───────────────────────────────────────────
$(SW_NAIVE): $(SRCDIR)/smith-waterman-alignment-naive-recursive.c
	$(CC) $(CFLAGS) $< -o $@

$(SW_MEMO): $(SRCDIR)/smith-waterman-alignment-top-down-memoization.c
	$(CC) $(CFLAGS) $< -o $@

$(SW_DP): $(SRCDIR)/smith-waterman-alignment-bottom-up-tabulation.c
	$(CC) $(CFLAGS) $< -o $@

# ── run all ──────────────────────────────────────────────────
run: all
	@echo "============================================================"
	@echo "  NW -- Naive Recursive"
	@echo "============================================================"
	@$(NW_NAIVE)
	@echo ""
	@echo "============================================================"
	@echo "  NW -- Top-Down Memoization"
	@echo "============================================================"
	@$(NW_MEMO)
	@echo ""
	@echo "============================================================"
	@echo "  NW -- Bottom-Up Tabulation"
	@echo "============================================================"
	@$(NW_DP)
	@echo ""
	@echo "============================================================"
	@echo "  SW -- Naive Recursive"
	@echo "============================================================"
	@$(SW_NAIVE)
	@echo ""
	@echo "============================================================"
	@echo "  SW -- Top-Down Memoization"
	@echo "============================================================"
	@$(SW_MEMO)
	@echo ""
	@echo "============================================================"
	@echo "  SW -- Bottom-Up Tabulation"
	@echo "============================================================"
	@$(SW_DP)

# ── clean ────────────────────────────────────────────────────
clean:
	rm -rf $(BINDIR)
	@echo "  Cleaned build artifacts."
