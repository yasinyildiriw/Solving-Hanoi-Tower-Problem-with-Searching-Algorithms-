🗼 Hanoi Kulesi Probleminin Arama Algoritmaları ile Çözümü

Bu proje, klasik Hanoi Kulesi problemini bir durum-uzay (state-space) arama problemi olarak ele alır ve bu problemi çözmek için farklı arama algoritmalarının (bilgisiz ve bilgili) uygulanmasını inceler.

📘 Problem Tanımı

Hanoi Kulesi, N adet diskin 3 çubuk (A, B, C) arasında belirli kurallara göre A çubuğundan C çubuğuna taşınması problemidir.

🔹 Kurallar

Her hamlede yalnızca bir disk taşınabilir.

Daima en üstteki disk hareket ettirilebilir.

Büyük bir disk, küçük bir diskin üzerine yerleştirilemez.

🔸 Bilgisiz (Uninformed) Arama Algoritmaları

Bu algoritmalar hedefin nerede olduğuna dair hiçbir sezgisel bilgiye (heuristic) sahip değildir. Yalnızca geçerli hamleleri sistematik olarak denerler.

1. Breadth-First Search (BFS)

Nasıl Çalışır:
Başlangıç durumundan itibaren katman katman arama yapar (1 hamlelik durumlar → 2 hamlelik durumlar → ...).

Uygulama:

Hedefe ulaşıldığında bulunan yol en kısa (optimal) yoldur.

Ancak durum sayısı 3ⁿ olduğundan, hafıza kullanımı çok yüksektir.

Sonuç:
✅ Optimal
❌ Yüksek hafıza gerektirir

2. Uniform-Cost Search (UCS)

Nasıl Çalışır:
Toplam maliyeti (g(n)) en düşük olan düğümü genişletir.

Uygulama:

Her hamlenin maliyeti 1 olduğu için, UCS ≡ BFS.

Aynı optimaliteye sahip, aynı hafıza sorununa sahip.

Sonuç:
✅ Optimal
❌ Yüksek hafıza kullanımı

3. Depth-First Search (DFS)

Nasıl Çalışır:
Mümkün olan en derin yola dalar, çıkmaza ulaşınca geri döner (backtracking).

Uygulama:

Döngüler (örneğin A→B→A) nedeniyle sonsuz döngü riski vardır.

Ziyaret kontrolü yapılmazsa tamamlanmış değildir.

İlk bulunan çözüm optimal olmayabilir.

Sonuç:
❌ Optimal değil
⚠️ Döngü kontrolü yapılmazsa tamamlanmamış

4. Depth-Limited Search (DLS)

Nasıl Çalışır:
Belirli bir derinlik limiti (L) altında DFS yapar.

Uygulama:

DFS’nin sonsuz döngü sorununu çözer.

Ancak doğru limit (L) bilinmezse çözüm bulunamaz.

Sonuç:
⚠️ Limit doğru seçilmezse başarısız

5. Iterative Deepening Search (IDS)

Nasıl Çalışır:
DLS’yi artan limitlerle tekrar tekrar çalıştırır:
L=1, 2, 3, ...

Uygulama:

BFS’nin optimalitesini, DFS’nin düşük hafıza kullanımıyla birleştirir.

Sonuç:
✅ Optimal
✅ Düşük hafıza kullanımı
💡 Bilgisiz arama için en dengeli yöntem

🧭 Bilgili (Informed / Heuristic) Arama Algoritmaları

Bu algoritmalar, hedefe ne kadar yakın olduklarını tahmin etmek için bir sezgisel fonksiyon (h(n)) kullanır.

🔹 Sezgisel Fonksiyon (Heuristic)

Hanoi için basit ve kabul edilebilir (admissible) bir fonksiyon:

ℎ
(
𝑛
)
=
Hedef 
c
¸
ubukta (C) olmayan disklerin sayısı
h(n)=Hedef 
c
¸
	​

ubukta (C) olmayan disklerin sayısı

Her hedefte olmayan disk en az bir kez taşınmak zorundadır → Bu, maliyeti abartmaz.

6. Greedy Best-First Search

Nasıl Çalışır:
Sadece sezgisel değeri (h(n)) en küçük olan düğümü genişletir.
Yani hedefe “en yakın” görünen yolu seçer.

Uygulama:

“Açgözlü” davranır; kısa vadede iyi görünse de toplam çözümü uzatabilir.

Sonuç:
❌ Optimal değil
✅ Genellikle hızlı ama hatalı kararlar verebilir

7. A* Search

Nasıl Çalışır:
Hem geçmiş maliyeti (g(n)) hem sezgisel tahmini (h(n)) dikkate alır:

𝑓
(
𝑛
)
=
𝑔
(
𝑛
)
+
ℎ
(
𝑛
)
f(n)=g(n)+h(n)

Uygulama:

g(n): yapılan hamle sayısı

h(n): hedefte olmayan disk sayısı

h(n) admissible olduğundan, A* optimaldir.

Sonuç:
✅ Optimal
❌ Hafıza kullanımı yüksek (BFS gibi)

8. Iterative Deepening A* (IDA*)

Nasıl Çalışır:
A*’ın sezgisel zekasını, IDS’nin düşük hafıza kullanımıyla birleştirir.
Derinlik yerine f(n) (g+h) limiti kullanır.

Uygulama:

f(n) limiti aşıldığında DFS budaması yapar.

Çözüm bulunamazsa limit artırılır ve yeniden aranır.

Sonuç:
✅ Optimal
✅ Düşük hafıza kullanımı
💡 Büyük N değerleri için en verimli yöntem
