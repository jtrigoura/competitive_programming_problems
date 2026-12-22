package practice;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.math.BigInteger;
import java.util.List;
import org.junit.jupiter.api.Test;
import practice.dp.Fibonacci;
import practice.dp.Knapsack;
import practice.dp.Luggage;
import practice.leetcode.MatrixProblems;
import practice.math.CardShuffle;
import practice.math.Combinations;
import practice.math.DrazilFactorial;
import practice.math.ReverseAndAdd;
import practice.math.UnitFractions;
import practice.math.VampireNumbers;
import practice.misc.PeskyMosquitoes;
import practice.misc.PythonSort;
import practice.misc.SocialConstraints;
import practice.misc.WarmUps;

class ProblemsTest {

    @Test
    void fibonacci() {
        assertEquals(BigInteger.ZERO, Fibonacci.fib(0));
        assertEquals(BigInteger.valueOf(55), Fibonacci.fib(10));
        assertEquals(new BigInteger("354224848179261915075"), Fibonacci.fib(100));
    }

    @Test
    void knapsack() {
        Knapsack.Result r = Knapsack.solve(new int[] {60, 100, 120}, new int[] {10, 20, 30}, 50);
        assertEquals(220, r.value());
        assertEquals(List.of(1, 2), r.items());
    }

    @Test
    void luggage() {
        assertFalse(Luggage.canSplit(1, 2, 1, 2, 1));
        assertTrue(Luggage.canSplit(2, 3, 4, 1, 2, 5, 10, 50, 3, 50));
        assertTrue(Luggage.canSplit(3, 5, 2, 7, 1, 7, 5, 2, 8, 9, 1, 25, 15, 8, 3, 1, 38, 45, 8, 1));
    }

    @Test
    void mathProblems() {
        assertEquals(75287520, Combinations.choose(100, 5));
        assertEquals(18564, Combinations.choose(18, 6));
        assertEquals("33222", DrazilFactorial.largest("1234"));
        assertEquals("555", DrazilFactorial.largest("555"));
        assertEquals(List.of(new UnitFractions.Pair(6, 3), new UnitFractions.Pair(4, 4)), UnitFractions.split(2));
        assertEquals(8, UnitFractions.split(12).size());
        assertEquals(new ReverseAndAdd.Result(4, 9339), ReverseAndAdd.solve(195));
        assertEquals(new ReverseAndAdd.Result(5, 45254), ReverseAndAdd.solve(265));
    }

    @Test
    void vampireNumbers() {
        assertTrue(VampireNumbers.isVampire(1260));
        assertFalse(VampireNumbers.isVampire(1261));
        assertEquals(126, VampireNumbers.nextVampire(10));
    }

    @Test
    void cardShuffle() {
        assertEquals(1, CardShuffle.roundsToRestore(5, 5));
        assertEquals(2, CardShuffle.roundsToRestore(5, 1));
        assertEquals(3, CardShuffle.roundsToRestore(3, 2));
    }

    @Test
    void socialConstraints() {
        assertEquals(6, SocialConstraints.countSeatings(3));
        assertEquals(2, SocialConstraints.countSeatings(3, new SocialConstraints.Rule(0, 1, -2)));
        assertEquals(4, SocialConstraints.countSeatings(3, new SocialConstraints.Rule(0, 1, 1)));
    }

    @Test
    void miscProblems() {
        assertEquals(4, PeskyMosquitoes.mostCaught(
                new double[][] {{0, 0}, {1, 0}, {0, 1}, {1, 1}, {9, 9}}, 1.5));
        assertEquals(1, PeskyMosquitoes.mostCaught(new double[][] {{0, 0}, {5, 5}}, 1));
        PythonSort.Snake late = new PythonSort.Snake(10, "2/1/2013");
        PythonSort.Snake early = new PythonSort.Snake(10, "11/30/2012");
        PythonSort.Snake light = new PythonSort.Snake(5, "1/1/2014");
        assertEquals(List.of(light, early, late), PythonSort.sort(List.of(late, early, light)));
    }

    @Test
    void warmUps() {
        assertEquals("<", WarmUps.compare(10, 20));
        assertEquals(2000, WarmUps.middle(1000, 2000, 3000));
        assertEquals("NE", WarmUps.quadrant(8, 9));
        assertEquals("divisa", WarmUps.quadrant(0, 9));
        assertEquals("success on day 3", WarmUps.snail(6, 3, 1, 10));
        assertEquals("failure on day 4", WarmUps.snail(10, 2, 1, 50));
        assertEquals("failure on day 7", WarmUps.snail(50, 5, 3, 14));
        assertEquals("failure on day 68", WarmUps.snail(50, 6, 4, 1));
        assertEquals("success on day 20", WarmUps.snail(50, 6, 3, 1));
        assertEquals(4, WarmUps.monthsUnderwater(30, 500, 15000, new double[] {.10, .03, .03, .002}));
    }

    @Test
    void matrixProblems() {
        int[][] m = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
        assertEquals(List.of(1, 2, 3, 6, 9, 8, 7, 4, 5), MatrixProblems.spiralOrder(m));
        assertEquals(List.of(1, 2, 3, 4), MatrixProblems.spiralOrder(new int[][] {{1, 2, 3, 4}}));
        assertArrayEquals(new int[] {1, 2, 4, 7, 5, 3, 6, 8, 9}, MatrixProblems.diagonalOrder(m));
        assertArrayEquals(new int[] {1, 2, 3}, MatrixProblems.diagonalOrder(new int[][] {{1}, {2}, {3}}));
        assertEquals(4, MatrixProblems.longestIncreasingPath(new int[][] {{9, 9, 4}, {6, 6, 8}, {2, 1, 1}}));
    }
}
