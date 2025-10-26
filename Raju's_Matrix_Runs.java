import java.io.BufferedReader;
import java.io.InputStreamReader;
import java.io.IOException;
import java.util.StringTokenizer;

public class Main {

    // Matris boyutları
    static int N, M;
    // Değerleri tutan matris (değerler büyük olabileceği için long)
    static long[][] matrix;
    // DP (hafızalı) tablosu
    // dp[r][c] = (r, c) hücresinden başlayan en uzun artan yolun uzunluğu
    static int[][] dp;

    // Hareket yönleri: sağ, sol, aşağı, yukarı
    static int[] dr = {0, 0, 1, -1};
    static int[] dc = {1, -1, 0, 0};

    /**
     * Verilen (r, c) koordinatının matris sınırları içinde olup olmadığını kontrol eder.
     */
    static boolean isValid(int r, int c) {
        return r >= 0 && r < N && c >= 0 && c < M;
    }

    /**
     * (r, c) hücresinden başlayan en uzun artan yolu bulan
     * hafızalı DFS fonksiyonu.
     */
    static int dfs(int r, int c) {
        // 1. Hafıza Kontrolü: Bu hücre daha önce hesaplandıysa, sonucu döndür.
        if (dp[r][c] != 0) {
            return dp[r][c];
        }

        // 2. Temel Durum: Her yol en az 1 uzunluğundadır (hücrenin kendisi).
        int maxLen = 1;

        // 3. Komşu Kontrolü (4 yön)
        for (int i = 0; i < 4; i++) {
            int nr = r + dr[i]; // yeni satır
            int nc = c + dc[i]; // yeni sütun

            // 4. Artan Koşul: Komşu geçerli mi VE değeri mevcut hücreden büyük mü?
            if (isValid(nr, nc) && matrix[nr][nc] > matrix[r][c]) {
                // 5. Özyineleme ve Güncelleme
                // Bu yoldan gidilirse toplam uzunluk 1 + (komşudan başlayan yol) olur.
                maxLen = Math.max(maxLen, 1 + dfs(nr, nc));
            }
        }

        // 6. Kaydet ve Döndür
        // Hesaplanan maksimum uzunluğu DP tablosuna kaydet.
        dp[r][c] = maxLen;
        return maxLen;
    }

    public static void main(String[] args) throws IOException {
        // Hızlı G/Ç için BufferedReader
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        StringTokenizer st = new StringTokenizer(br.readLine());

        N = Integer.parseInt(st.nextToken());
        M = Integer.parseInt(st.nextToken());

        matrix = new long[N][M];
        dp = new int[N][M]; // Java'da int dizileri varsayılan olarak 0 ile dolar

        // Matrisi oku
        for (int i = 0; i < N; i++) {
            st = new StringTokenizer(br.readLine());
            for (int j = 0; j < M; j++) {
                matrix[i][j] = Long.parseLong(st.nextToken());
            }
        }

        // En uzun yolu bulmak için genel maksimum değişkeni
        int overallMax = 0;

        // En uzun yol matrisin herhangi bir yerinden başlayabilir,
        // bu yüzden her hücreyi başlangıç noktası olarak denemeliyiz.
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < M; j++) {
                // dfs(i, j) çağrısı (i, j)'den başlayan en uzun yolu bulur
                // ve sonucu dp[i][j]'ye kaydeder.
                overallMax = Math.max(overallMax, dfs(i, j));
            }
        }

        // Sonucu yazdır
        System.out.println(overallMax);
    }
}