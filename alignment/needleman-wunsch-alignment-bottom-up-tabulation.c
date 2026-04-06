/*
 * ============================================================
 *  Needleman-Wunsch Global Alignment -- Bottom-Up Tabulation
 * ============================================================
 *  Algorithm  : Needleman-Wunsch (1970)
 *  Type       : Global Alignment
 *  Approach   : Bottom-Up Dynamic Programming (Tabulation)
 *  Complexity : Time O(n*m) | Space O(n*m)
 *
 *  Recurrence:
 *    F[i][j] = max {
 *        F[i-1][j-1] + s(a_i, b_j)   -- diagonal (match/mismatch)
 *        F[i-1][j]   + GAP            -- up       (gap in seq B)
 *        F[i][j-1]   + GAP            -- left     (gap in seq A)
 *    }
 *
 *  Initialization:
 *    F[0][j] = j * GAP   (first row)
 *    F[i][0] = i * GAP   (first col)
 *
 *  Traceback : Bottom-right F[n][m] --> Top-left F[0][0]
 *
 *  This is the standard "production" version of Needleman-Wunsch
 *  used in tools like EMBOSS Needle and BioPython pairwise2.
 *
 *  Sequences:
 *    Seq A : GATTACA
 *    Seq B : GCATGCU
 *
 *  Compile: gcc needleman-wunsch-alignment-bottom-up-tabulation.c -o nw_dp
 *  Run    : ./nw_dp
 * ============================================================
 * ============================================================
 */

#include <stdio.h>
#include <string.h>

#define MATCH     1
#define MISMATCH -1
#define GAP      -2
#define MAXLEN    50

/* ── helpers ─────────────────────────────────────────────── */

static int max3(int a, int b, int c)
{
    return (a >= b && a >= c) ? a : (b >= c ? b : c);
}

static int score(char a, char b)
{
    return (a == b) ? MATCH : MISMATCH;
}

/* ── build matrix ────────────────────────────────────────── */

void build_matrix(char *s1, char *s2, int n, int m, int dp[][MAXLEN])
{
    /* initialize borders */
    for (int i = 0; i <= n; i++) dp[i][0] = i * GAP;
    for (int j = 0; j <= m; j++) dp[0][j] = j * GAP;

    /* fill row by row */
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            int diag = dp[i-1][j-1] + score(s1[i-1], s2[j-1]);
            int up   = dp[i-1][j]   + GAP;
            int left = dp[i][j-1]   + GAP;
            dp[i][j] = max3(diag, up, left);
        }
    }
}

/* ── print matrix ────────────────────────────────────────── */

void print_matrix(char *s1, char *s2, int n, int m, int dp[][MAXLEN])
{
    printf("\n  Scoring Matrix (D):\n\n");
    printf("      ");
    printf("   -  ");
    for (int j = 0; j < m; j++) printf("   %c  ", s2[j]);
    printf("\n");

    for (int i = 0; i <= n; i++) {
        printf("  %c   ", (i == 0) ? '-' : s1[i-1]);
        for (int j = 0; j <= m; j++) {
            printf("%4d  ", dp[i][j]);
        }
        printf("\n");
    }
}

/* ── traceback ───────────────────────────────────────────── */

void traceback(char *s1, char *s2, int n, int m, int dp[][MAXLEN],
               char *a, char *mid, char *b)
{
    int i = n, j = m, idx = 0;
    char ra[MAXLEN], rmid[MAXLEN], rb[MAXLEN];

    while (i > 0 || j > 0) {
        if (i > 0 && j > 0 &&
            dp[i][j] == dp[i-1][j-1] + score(s1[i-1], s2[j-1]))
        {
            ra[idx]   = s1[i-1];
            rb[idx]   = s2[j-1];
            rmid[idx] = (s1[i-1] == s2[j-1]) ? '|' : '.';
            i--; j--;
        }
        else if (i > 0 && dp[i][j] == dp[i-1][j] + GAP)
        {
            ra[idx]   = s1[i-1];
            rb[idx]   = '-';
            rmid[idx] = ' ';
            i--;
        }
        else
        {
            ra[idx]   = '-';
            rb[idx]   = s2[j-1];
            rmid[idx] = ' ';
            j--;
        }
        idx++;
    }

    /* reverse into output buffers */
    for (int k = 0; k < idx; k++) {
        a[k]   = ra[idx-1-k];
        mid[k] = rmid[idx-1-k];
        b[k]   = rb[idx-1-k];
    }
    a[idx] = mid[idx] = b[idx] = '\0';
}

/* ── main ────────────────────────────────────────────────── */

int main(void)
{
    char *s1 = "GATTACA";
    char *s2 = "GCATGCU";
    int   n  = (int)strlen(s1);
    int   m  = (int)strlen(s2);
    int   dp[MAXLEN][MAXLEN];

    build_matrix(s1, s2, n, m, dp);

    printf("============================================================\n");
    printf("  Needleman-Wunsch Global Alignment -- Bottom-Up Tabulation\n");
    printf("============================================================\n");
    printf("  Seq A : %s\n", s1);
    printf("  Seq B : %s\n", s2);
    printf("  Match=%d  Mismatch=%d  Gap=%d\n", MATCH, MISMATCH, GAP);

    print_matrix(s1, s2, n, m, dp);

    char a[MAXLEN], mid[MAXLEN], b[MAXLEN];
    traceback(s1, s2, n, m, dp, a, mid, b);

    printf("\n  --- METHOD 3: BOTTOM-UP TABULATION ---\n");
    printf("  Score : %d\n\n", dp[n][m]);
    printf("  Seq A : %s\n", a);
    printf("          %s\n", mid);
    printf("  Seq B : %s\n", b);
    printf("============================================================\n");

    return 0;
}
