package practice.math;

/**
 * Deal a deck into piles, then stack the piles back up. How many rounds until the deck is back in
 * its first order? The answer is the least common multiple of the permutation's cycle lengths.
 */
public final class CardShuffle {

    private CardShuffle() {}

    public static long roundsToRestore(int cards, int piles) {
        int[] next = new int[cards];
        int position = 0;
        for (int pile = 0; pile < piles; pile++) {
            // Each pile is picked up with its last dealt card on top.
            int last = pile + (cards - 1 - pile) / piles * piles;
            for (int card = last; pile < cards && card >= 0; card -= piles) {
                next[position++] = card;
            }
        }
        boolean[] seen = new boolean[cards];
        long rounds = 1;
        for (int i = 0; i < cards; i++) {
            int length = 0;
            for (int j = i; !seen[j]; j = next[j]) {
                seen[j] = true;
                length++;
            }
            if (length > 0) {
                rounds = Math.multiplyExact(rounds / gcd(rounds, length), length);
            }
        }
        return rounds;
    }

    private static long gcd(long a, long b) {
        return b == 0 ? a : gcd(b, a % b);
    }
}
