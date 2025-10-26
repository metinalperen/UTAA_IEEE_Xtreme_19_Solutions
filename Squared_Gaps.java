import java.io.BufferedReader;
import java.io.InputStreamReader;
import java.io.PrintWriter;
import java.util.ArrayDeque;
import java.util.Arrays;
import java.util.StringTokenizer;

public class Main {

    // CHT için bir doğruyu temsil eden sınıf (y = mx + c)
    static class Line {
        long m, c;

        Line(long m, long c) {
            this.m = m;
            this.c = c;
        }

        // x noktasında doğrunun değerini hesapla
        long eval(long x) {
            return m * x + c;
        }
    }

    // Convex Hull Trick yapısı (Deque optimizasyonu)
    // Artan eğimler (m) ekler ve artan x değerleri için sorgu yapar
    static class CHT {
        ArrayDeque<Line> hull = new ArrayDeque<>();
        
        // İki doğrunun kesişim noktasını (x koordinatı) bulur
        double intersect(Line l1, Line l2) {
            return (double) (l2.c - l1.c) / (l1.m - l2.m);
        }

        // Yeni bir doğru ekler (m: eğim, c: y-keseni)
        void addLine(long m, long c) {
            Line newLine = new Line(m, c);
            
            // Üst zarfı korumak için gereksiz doğruları kaldır
            while (hull.size() >= 2) {
                Line l2 = hull.pollLast();
                Line l1 = hull.peekLast();
                if (intersect(l1, l2) >= intersect(l2, newLine)) {
                    // l2 gereksiz, kaldırmaya devam et
                } else {
                    hull.addLast(l2); // l2'yi geri koy
                    break;
                }
            }
            hull.addLast(newLine);
        }

        // x noktasındaki maksimum y değerini sorgular
        long query(long x) {
            if (hull.isEmpty()) {
                return NEGINF;
            }
            
            // Artan x sorguları için, artık optimal olmayan doğruları baştan kaldır
            while (hull.size() >= 2) {
                Line l1 = hull.pollFirst();
                Line l2 = hull.peekFirst();
                if (l1.eval(x) <= l2.eval(x)) {
                    // l1 artık optimal değil, kalıcı olarak kaldır
                } else {
                    hull.addFirst(l1); // l1'i geri koy
                    break;
                }
            }
            return hull.peekFirst().eval(x);
        }
    }

    // Çok küçük bir değeri (negatif sonsuz) temsil eder
    static final long NEGINF = -1_000_000_000_000_000_000L;

    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        PrintWriter out = new PrintWriter(System.out);

        int n = Integer.parseInt(br.readLine());
        String a = br.readLine();
        int m = Integer.parseInt(br.readLine());
        String b = br.readLine();
        StringTokenizer st = new StringTokenizer(br.readLine());
        int match = Integer.parseInt(st.nextToken());
        int mismatch = Integer.parseInt(st.nextToken());
        int gap = Integer.parseInt(st.nextToken());

        // DP tabloları
        long[][] M = new long[n + 1][m + 1];
        long[][] I = new long[n + 1][m + 1]; // Dikey boşluk (a[i] ile '-' eşleşir)
        long[][] D = new long[n + 1][m + 1]; // Yatay boşluk (b[j] ile '-' eşleşir)

        for (int i = 0; i <= n; i++) {
            Arrays.fill(M[i], NEGINF);
            Arrays.fill(I[i], NEGINF);
            Arrays.fill(D[i], NEGINF);
        }

        // Temel durumlar
        M[0][0] = 0;
        for (int i = 1; i <= n; i++) {
            I[i][0] = (long) i * i * gap;
        }
        for (int j = 1; j <= m; j++) {
            D[0][j] = (long) j * j * gap;
        }

        long cost = -gap; // CHT için pozitif maliyet

        // Her sütun için bir CHT yapısı (I[i][j]'yi hesaplamak için)
        CHT[] cht_I = new CHT[m + 1];
        for (int j = 0; j <= m; j++) {
            cht_I[j] = new CHT();
            // p = 0 için CHT'yi başlat
            long f_val = (j == 0) ? 0 : D[0][j]; // max(M[0][j], D[0][j])
            long m_p = 0;
            long c_p = f_val;
            cht_I[j].addLine(m_p, c_p);
        }

        // Ana DP döngüsü
        for (int i = 1; i <= n; i++) {
            // Her satır için yeni bir CHT (D[i][j]'yi hesaplamak için)
            CHT cht_D = new CHT();
            // p = 0 için CHT'yi başlat
            long f_val = I[i][0]; // max(M[i][0], I[i][0])
            long m_p = 0;
            long c_p = f_val;
            cht_D.addLine(m_p, c_p);

            for (int j = 1; j <= m; j++) {
                
                // 1. M[i][j]'yi hesapla
                long prev_score = Math.max(M[i - 1][j - 1], Math.max(I[i - 1][j - 1], D[i - 1][j - 1]));
                if (prev_score != NEGINF) {
                    int s_cost = (a.charAt(i - 1) == b.charAt(j - 1)) ? match : mismatch;
                    M[i][j] = prev_score + s_cost;
                }

                // 2. I[i][j]'yi hesapla (CHT sorgusu)
                long max_i_gap = cht_I[j].query(i);
                if (max_i_gap != NEGINF) {
                    I[i][j] = -(long) i * i * cost + max_i_gap;
                }

                // 3. D[i][j]'yi hesapla (CHT sorgusu)
                long max_d_gap = cht_D.query(j);
                if (max_d_gap != NEGINF) {
                    D[i][j] = -(long) j * j * cost + max_d_gap;
                }

                // 4. cht_I[j]'yi p=i için güncelle
                f_val = Math.max(M[i][j], D[i][j]);
                if (f_val != NEGINF) {
                    m_p = 2L * i * cost;
                    c_p = f_val - (long) i * i * cost;
                    cht_I[j].addLine(m_p, c_p);
                }

                // 5. cht_D'yi p=j için güncelle
                f_val = Math.max(M[i][j], I[i][j]);
                if (f_val != NEGINF) {
                    m_p = 2L * j * cost;
                    c_p = f_val - (long) j * j * cost;
                    cht_D.addLine(m_p, c_p);
                }
            }
        }

        // Nihai sonuç
        long ans = Math.max(M[n][m], Math.max(I[n][m], D[n][m]));
        out.println(ans);

        out.flush();
        out.close();
        br.close();
    }
}