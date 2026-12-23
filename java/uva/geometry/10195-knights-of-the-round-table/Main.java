// UVa 10195 - The Knights Of The Round Table
// Radius of the inscribed circle: the area from Heron's formula divided by the semiperimeter.
import java.io.*;

public class Main {
    static final StreamTokenizer in = new StreamTokenizer(new BufferedReader(new InputStreamReader(System.in)));

    static boolean hasNext() throws IOException {
        boolean more = in.nextToken() != StreamTokenizer.TT_EOF;
        in.pushBack();
        return more;
    }

    static double nextDouble() throws IOException {
        in.nextToken();
        return in.nval;
    }

    public static void main(String[] args) throws IOException {
        while (hasNext()) {
            double a = nextDouble(), b = nextDouble(), c = nextDouble();
            double s = (a + b + c) / 2;
            double area = Math.sqrt(Math.max(0, s * (s - a) * (s - b) * (s - c)));
            System.out.printf("The radius of the round table is: %.3f%n", s > 0 ? area / s : 0);
        }
    }
}
