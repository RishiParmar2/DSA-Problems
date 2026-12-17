
import java.util.*;

public class TopKFreqElement {

    static int[] topKFreq(int a[], int n, int k) {

        HashMap<Integer, Integer> freq = new HashMap<>();

        for (int num : a) {
            freq.put(num, freq.getOrDefault(num, 0) + 1);
        }

        ArrayList<Map.Entry<Integer, Integer>> entries = new ArrayList<>(freq.entrySet());

        int m = entries.size();

        for (int i = 0; i < m - 1; i++) {
            for (int j = 0; j < m - 1 - i; j++) {

                if (entries.get(j).getValue() <
                    entries.get(j + 1).getValue()) {

                    Map.Entry<Integer, Integer> temp = entries.get(j);

                    entries.set(j, entries.get(j + 1));
                    entries.set(j + 1, temp);
                }
            }
        }

        int[] result = new int[k];

        for (int i = 0; i < k; i++) {
            result[i] = entries.get(i).getKey();
        }

        return result;
    }

    public static void main(String[] args) {

        Scanner sc = new Scanner(System.in);

        System.out.println("Enter n:");
        int n = sc.nextInt();

        int a[] = new int[n];

        System.out.println("Enter array elements:");

        for (int i = 0; i < n; i++) {
            a[i] = sc.nextInt();
        }

        System.out.println("Enter k:");
        int k = sc.nextInt();

        if (k < 1 || k > n) {
            System.out.println("Invalid k");
            sc.close();
            return;
        }

        int result[] = topKFreq(a, n, k);

        System.out.println("Top K Frequent Elements:");
        System.out.println(Arrays.toString(result));

        sc.close();
    }
}
