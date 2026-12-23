// UVa 378 - Intersecting Lines
// Cross products tell parallel lines from equal ones. Otherwise solve for the point with
// determinants.
import java.io.*;

public class Main {
    static final StreamTokenizer in = new StreamTokenizer(new BufferedReader(new InputStreamReader(System.in)));

    static int nextInt() throws IOException {
        in.nextToken();
        return (int) in.nval;
    }

    public static void main(String[] args) throws IOException {
        int n = nextInt();
        System.out.println("INTERSECTING LINES OUTPUT");
        while (n-- > 0) {
            double x1 = nextInt(), y1 = nextInt(), x2 = nextInt(), y2 = nextInt();
            double x3 = nextInt(), y3 = nextInt(), x4 = nextInt(), y4 = nextInt();
            double det = (x2 - x1) * (y4 - y3) - (y2 - y1) * (x4 - x3);
            if (det == 0) {
                boolean same = (x2 - x1) * (y3 - y1) == (y2 - y1) * (x3 - x1);
                System.out.println(same ? "LINE" : "NONE");
                continue;
            }
            double t = ((x3 - x1) * (y4 - y3) - (y3 - y1) * (x4 - x3)) / det;
            double x = x1 + t * (x2 - x1), y = y1 + t * (y2 - y1);
            if (Math.abs(x) < 0.005) x = 0;  // avoid printing -0.00
            if (Math.abs(y) < 0.005) y = 0;
            System.out.printf("POINT %.2f %.2f%n", x, y);
        }
        System.out.println("END OF OUTPUT");
    }
}
