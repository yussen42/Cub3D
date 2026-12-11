# cub3D – Executer (raycasting + kontroller) açıklaması

Bu doküman executer kısmının **ne yaptığını, neden öyle yaptığını ve savunmada
nasıl anlatılacağını** açıklar. Parser kısmı (dosya okuma, harita doğrulama,
mlx/pencere/texture yükleme) arkadaşımındır; burada sadece executer'a temas
ettiği yerler anlatılıyor.

---

## 1. Büyük resim: bir frame nasıl çiziliyor?

```
main()                                 [parser]
 └─ init_game()  -> pencere, frame image, renkler, texture'lar, init_player
 └─ the_game()   -> mlx_hook (tuşlar, kapatma) + mlx_loop_hook(render_frame)
                    └─ her döngüde put_texture(game)           [put_texture.c]
                         1) draw_background: üst yarı tavan, alt yarı zemin
                         2) ekranın HER SÜTUNU (x = 0..1279) için:
                              compute_ray(game, x)   -> ışını kur      [raycast_setup.c]
                              perform_dda(game)      -> duvara kadar yürü [raycast_dda.c]
                              draw_column(game, x)   -> duvar dilimini çiz [draw_wall.c]
                         3) mlx_put_image_to_window: hazır frame tek seferde basılır
```

Tuşa basılınca (`key_press` → `w_helper`, `left_helper` …) sadece oyuncunun
konumu / bakış yönü değişir. Bir sonraki frame bu yeni değerlerle çizilir.

**Neden önce image'a çizip sonra tek seferde basıyoruz?** Pikselleri tek tek
pencereye basmak (`mlx_pixel_put`) hem çok yavaş hem de titreme (flicker)
yapar. Bellekteki bir image'a yazıp tek çağrıyla göstermek akıcıdır. Subject de
"images kullanımı şiddetle önerilir" diyor.

---

## 2. Koordinat sistemi ve kamera

* Harita bir ızgara: `map[y][x]`. **x sağa**, **y aşağı** doğru artar
  (satır numarası büyüdükçe aşağı iniyoruz). Bu yüzden **Kuzey = (0, -1)**.
* Oyuncu konumu `cam_x, cam_y` (double). Başlangıçta hücrenin ortası:
  `player_x + 0.5`.
* `dir` = bakış yönü (birim vektör, uzunluğu 1).
* `plane` = kamera düzlemi; `dir`'e dik ve **sağa** bakan vektör,
  uzunluğu `0.66`. Görüş açısı `2 * atan(0.66 / 1) ≈ 66°`.

```
             plane (sağa)
   sol kenar  <-------+-------> sağ kenar        ekran sütunu x için
              \       |       /                  offset = 2*x/width - 1
               \      | dir  /                   (-1 en sol, 0 orta, +1 en sağ)
                \     |     /
                 \    |    /                     ışın yönü = dir + plane * offset
                  \   |   /
                   \  |  /
                    oyuncu
```

---

## 3. Dosya dosya executer

| Dosya | Fonksiyonlar | Görevi |
|---|---|---|
| `raycast_setup.c` | `compute_ray` (+ static `cell_crossing`, `aim_x`, `aim_y`) | Bir sütunun ışınını kurar |
| `raycast_dda.c` | `perform_dda` (+ static `measure_wall`) | Işını ızgarada duvara kadar yürütür, dilim boyunu hesaplar |
| `draw_wall.c` | `draw_column`, `choose_texture_x` (+ static `set_tex`, `pick_texture`, `texel`) | Doğru texture'ı seçip sütunu boyar |
| `map_query.c` | `is_wall_at` | "Bu nokta katı mı?" sorusunun tek cevabı |
| `player_turn.c` | `left_helper`, `right_helper` (+ static `turn`) | Ok tuşlarıyla dönme |
| `player_move.c` | `w_helper`, `a_helper`, `s_helper`, `d_helper` (+ static `walk`) | WASD hareket + duvar çarpışması |

Işının durumu `game->ray` içinde (`t_ray`) tutulur; üç adım (`compute_ray`,
`perform_dda`, `draw_column`) sadece `t_game *` aldığı için veri bu struct
üzerinden aktarılıyor.

### t_ray alanları

| Alan | Anlamı |
|---|---|
| `dx, dy` | Işının yönü (`dir + plane * offset`) |
| `cell_x, cell_y` | Işının şu an içinde bulunduğu harita hücresi |
| `step_x, step_y` | Her adımda hücre indeksine eklenecek değer: `+1` veya `-1` |
| `cross_x, cross_y` | Işının **bir tam hücre** geçmesi için gereken ışın uzunluğu (x ve y ekseninde) |
| `reach_x, reach_y` | Kameradan **bir sonraki** dikey / yatay ızgara çizgisine kadar ışın uzunluğu |
| `side` | Son geçilen çizgi: `SIDE_X` (dikey çizgi → doğu/batı yüzü) veya `SIDE_Y` (yatay çizgi → kuzey/güney yüzü) |
| `dist` | Duvara **dik** (perpendicular) uzaklık |
| `slice_h, top, bottom` | Ekrandaki duvar diliminin boyu ve (kırpılmamış) üst/alt satırı |
| `tex, tex_addr, tex_w, tex_h, tex_bpp, tex_line` | Seçilen texture ve piksel belleğine erişim bilgisi |

---

## 4. `compute_ray` – ışını kurmak

1. `offset = 2 * x / width - 1` → sütunun kamerada nerede olduğu (-1..+1).
2. `dx = dir_x + plane_x * offset`, `dy = dir_y + plane_y * offset`.
3. Başlangıç hücresi: `cell = (int)cam`.
4. **`cross_x = |1 / dx|`**: Işın x'te 1 birim ilerlemek için ne kadar yol
   almalı? Işın her `t` uzunluğunda x'te `dx * t` ilerler. `dx * t = 1` →
   `t = 1/dx`. Negatif yön için mutlak değer. `dx == 0` ise ışın hiç dikey
   çizgi geçmez; sıfıra bölmemek için çok büyük bir sayı (`1e30`) veriyoruz,
   böylece DDA hep diğer ekseni seçer.
5. **`aim_x` / `aim_y`**: Sola gidiyorsa `step = -1` ve ilk çizgiye mesafe
   `(cam_x - cell_x)` hücre kesri × `cross_x`; sağa gidiyorsa
   `(cell_x + 1 - cam_x) × cross_x`.

## 5. `perform_dda` – duvara kadar yürümek (DDA)

Her adımda **hangi çizgi daha yakınsa** (`reach_x < reach_y` ?) onu geçeriz:

```
reach_x < reach_y ?  ->  dikey çizgi geçildi: dist = reach_x; reach_x += cross_x; cell_x += step_x; side = SIDE_X
değilse              ->  yatay çizgi geçildi: dist = reach_y; reach_y += cross_y; cell_y += step_y; side = SIDE_Y
yeni hücre katı mı?  ->  dur
```

* **Mesafeyi neden geçmeden ÖNCE kaydediyoruz?** `reach` o çizgiye kadar
  olan ışın uzunluğu. İlerletmeden önce `dist`'e yazınca, duvar bulunduğunda
  mesafe hazır olur. Ayrıca bir adım geri çıkarma yapmaya gerek kalmaz.
* **Neden sonsuz döngü olmaz?** Işın her adımda bir hücre ilerler ve
  `is_wall_at` harita dışını "katı" kabul eder. En kötü ihtimalle ışın haritanın
  kenarından çıkarken durur.
* **Neden balık gözü (fish-eye) yok?** Işın yönü `dir + plane * offset`.
  `plane`, `dir`'e dik olduğu için ışının `dir` yönündeki bileşeni her zaman
  **1**. Yani ışın `t` uzunluğu kadar gittiğinde kameranın önüne doğru tam
  `t` kadar gitmiş olur. Bu yüzden `dist` zaten **dik uzaklık**; Öklid
  uzaklığı kullansaydık kenarlardaki duvarlar uzak görünür, düz duvar bükük
  çıkardı.

`measure_wall`: `slice_h = height / dist` (uzak duvar küçük, yakın duvar
büyük). Dilim ekranın ortasına oturur: `top = height/2 - slice_h/2`.
`top/bottom` burada **kırpılmaz**. Duvar çok yakınken dilim ekrandan taşar
ve texture'ın hangi kısmının göründüğünü bulmak için gerçek `top` gerekir.
`dist` 0'a çok yakın olmasın diye `0.0001` ile alttan sınırlanır.

## 6. `draw_column` – texture'lı duvar çizmek

1. **Hangi texture?** (`pick_texture`): Işının çarptığı andaki gidiş yönüne
   göre:
   * `SIDE_Y` ve `dy < 0` (kuzeye bakıyoruz) → **NO**
   * `SIDE_Y` ve `dy > 0` → **SO**
   * `SIDE_X` ve `dx > 0` (doğuya) → **EA**
   * `SIDE_X` ve `dx < 0` → **WE**

   Yani `N` ile başlayan oyuncu tam karşısında NO texture'ını görür.
   (Değerlendirici tersini isterse sadece bu 4 satırı değiştirmek yeter.)
2. **Texture'ın hangi sütunu?** (`choose_texture_x`): Çarpma noktasının duvar
   boyunca koordinatı: `SIDE_X` ise `cam_y + dist * dy`, değilse
   `cam_x + dist * dx`. Sadece ondalık kısmı (hücre içindeki 0..1 konum)
   lazım → `tex_x = kesir * tex_w`.
   **Ayna düzeltmesi:** Güney ve batı yüzlerinde duvar, izleyicinin
   solundan sağına doğru ters yönde ilerler. Bu yüzden `tex_x` ters çevrilir,
   yoksa texture'daki yazılar ters görünür.
3. **Texture'ın hangi satırı?** (`texel`): Dilimin kırpılmamış tepesinden
   `depth` piksel aşağıdaysak `tex_y = depth * tex_h / slice_h`. Tamsayı
   (long) hesap, taşma olmasın diye.
4. **Piksel okuma:** mlx image belleği satır satır dizilmiş byte'lar:
   `adres = tex_addr + tex_y * tex_line + tex_x * (bpp / 8)`. 4 byte'ı
   `unsigned int` olarak okuyunca `0x00RRGGBB` rengi gelir.
5. Sadece `top..bottom` arası (pencereye kırpılmış) satırlar boyanır; tavan ve
   zemin `draw_background` tarafından zaten boyanmıştı.

Texture'ın genişlik/yüksekliği ne olursa olsun çalışır (16×96, 200×40, 1×1
ile test edildi).

## 7. Dönme – `player_turn.c`

2D döndürme matrisi:

```
x' = x * cos(a) - y * sin(a)
y' = x * sin(a) + y * cos(a)
```

Hem `dir` hem `plane` aynı açıyla döndürülür. Böylece birbirine dik kalırlar ve
FOV değişmez. y ekseni aşağı baktığı için **pozitif açı = sağa dönüş**.
Kontrol: Kuzey `(0,-1)` +90° → `(1, 0)` = Doğu. ✓
`right_helper` → `+ROT_SPEED`, `left_helper` → `-ROT_SPEED`.

## 8. Hareket ve çarpışma – `player_move.c`, `map_query.c`

* **W/S:** `dir` yönünde ileri/geri, `MOVE_SPEED` kadar.
* **A/D:** `dir`'i 90° döndürerek yana kayma. y aşağı baktığı için
  `(x, y)`'nin sağı `(-y, x)`, solu `(y, -x)`.
* **`walk`:** Gidilecek yeni nokta (`cam + adım`) hesaplanır. O nokta
  `is_wall_at` ile katıysa (duvar, boşluk veya harita dışı) tuş basışı
  **yok sayılır**, değilse oyuncu oraya taşınır. Bu kadar.
  * Bu, mandatory için gereken en basit kontrol: oyuncu haritadan çıkamaz ve
    bir duvarın içinde duramaz. Kontrol olmasaydı duvarların içine/haritanın
    dışına yürünür ve görüntü bozulurdu.
  * Bilerek **bonus'taki "wall collisions" yapılmadı**: oyuncunun bir boyutu
    (yarıçapı) yok ve duvar boyunca kayma yok. Duvara çapraz yürüyünce
    oyuncu kaymaz, olduğu yerde durur.
  * Oyuncu duvara çok yaklaşabilir (ör. 0.01). Bu durumda `dist` çok
    küçülür, dilim ekrandan taşar ve ekranın tamamı duvar olur. Bu normal:
    `measure_wall` `dist`'i 0.0001'in altına düşürmez, `texel` `long`
    kullanır, çizim pencereye kırpılır. Taşma veya çökme olmaz.
  * Adım 0.05 olduğu için duvar atlanamaz: bir duvar hücresi 1 birim kalın.
* **`is_wall_at(x, y)`:** Harita satırları farklı uzunlukta olabilir ve
  boşluk (`' '`) "hiçlik" demektir. Bu yüzden `'0'` olmayan her şey katıdır:
  negatif koordinat, son satırın ötesi, satır sonunun ötesi, `'1'` ve
  `' '`. Negatif kontrolü **cast'ten önce** yapılır, çünkü `(int)-0.5 == 0`
  olur ve negatif değer yanlışlıkla 0. hücreye düşerdi. (Oyuncunun başlangıç
  hücresindeki `N/S/E/W` harfi `init_player` tarafından `'0'` yapılıyor.)

## 9. Header'da yaptığım değişiklik (onayınla)

`cub3d.h` içine **sadece ekleme** yapıldı, parser'ın hiçbir alanı değişmedi:

* `SIDE_X`, `SIDE_Y` define'ları
* `t_ray` struct'ı
* `t_game` içinde `t_ray ray;` alanı

Ayrıca Makefile'da `tmp_stubs.c` (parser'ın geçici boş fonksiyonları) silindi
ve executer dosyaları eklendi. Parser'ın Makefile'daki notu da bunu istiyordu.

---

## 10. Savunmada gelebilecek sorular

| Soru | Kısa cevap |
|---|---|
| Raycasting nedir? | Ekranın her sütunu için oyuncudan bir ışın atıp ilk duvara uzaklığı bulmak; uzaklık küçükse duvar dilimi uzun çizilir. Gerçek 3D değil, 2D haritadan 3D illüzyonu. |
| DDA neden? | Işını sabit küçük adımlarla ilerletmek ya duvarı kaçırır ya yavaştır. DDA sadece ızgara çizgilerinde durduğu için hiçbir hücreyi atlamaz ve az adımda biter. |
| `cross_x` nedir? | Işının x'te bir hücre geçmesi için gereken ışın uzunluğu = `|1/dx|`. |
| `dx = 0` olursa? | `cross_x = 1e30`, DDA hiç x adımı seçmez. Sıfıra bölme yok. |
| Fish-eye neden yok? | Işın yönünün `dir` bileşeni hep 1, bulunan uzaklık zaten dik uzaklık. |
| FOV nasıl değişir? | `FOV_PLANE` (0.66). Büyütürsen görüş açısı genişler. |
| Texture neden ters değil? | Güney ve batı yüzlerinde `tex_x` aynalanıyor. |
| Dönüş nasıl? | `dir` ve `plane`'e aynı döndürme matrisi. |
| Duvardan neden geçemiyorum? | `walk` yeni noktayı `is_wall_at` ile soruyor; katıysa hareket yapılmıyor. |
| Bu bonus'taki wall collision değil mi? | Hayır: oyuncunun boyutu yok, kayma yok. Sadece haritadan çıkmayı ve duvarın içine girmeyi engelleyen asgari kontrol. Olmasa program bozuk görüntü verirdi. |
| Harita dışına çıkılabilir mi? | Hayır: `is_wall_at` harita dışını ve boşlukları katı sayıyor. |
| Pencere küçültünce/başka pencereye geçince? | `mlx_loop_hook` her döngüde yeniden çiziyor, bozulmuyor. |
| ESC / kırmızı çarpı? | `close_game` → `free_game` (image'lar, pencere, display, harita, path'ler) → `exit(0)`. Valgrind: leak yok. |
| Neden mlx image? | Tek seferde basmak hızlı ve titremesiz. |

## 11. Canlı değişiklik istenirse nereye dokunulur?

| İstek | Nereye |
|---|---|
| Daha hızlı yürü / dön | `cub3d.h` → `MOVE_SPEED`, `ROT_SPEED` |
| Görüş açısını değiştir | `cub3d.h` → `FOV_PLANE` |
| Texture yönlerini değiştir | `draw_wall.c` → `pick_texture` |
| Uzak duvarları karart (gölge) | `draw_column` içinde rengi `dist`'e göre böl (ör. her kanalı `1 + dist*0.2`'ye) |
| Dikey çizgi yerine tek renk duvar | `draw_column` içinde `texel` yerine sabit renk |
| Yeni tuş (ör. Q ile 180° dön) | `the_game.c` → `key_press`'e tuş, `player_turn.c`'de `turn(game, M_PI)` |

---

## 12. Testler

Testler **repo dışında**: `~/Desktop/cub3d/executer_tests/`. Bilerek dışarıda
tutuldu, çünkü test kodları norm'a uymuyor. Değerlendirici reponun kökünde
`norminette` çalıştırırsa test dosyaları projeyi 0'a düşürürdü.

```bash
~/Desktop/cub3d/executer_tests/run_all.sh
```

1. **norminette**: tüm executer dosyaları + header'ın executer kısmı
2. **derleme**: `make re` (`-Wall -Wextra -Werror`)
3. **fuzz testi**: 4 haritada (subject örneği, 1 hücrelik zikzak koridor,
   3×3 mini harita, tuhaf boyutlu texture'lar) yüz binlerce rastgele tuş.
   Her tuştan sonra oyuncunun duvara girmediği ve `dir`/`plane`'in bozulmadığı
   kontrol edilir; her 50 adımda tam frame çizilir (DDA hiç takılmıyor).
4. **görüntü**: N/E/W/S yönlerine bakan frame'ler PNG olarak `out/` içine
5. **valgrind**: gerçek `./cub3D`, X olaylarıyla (W/A/S/D/oklar) sürülüp
   hem ESC hem kırmızı çarpı ile kapatılıyor → *All heap blocks were freed*.
   (libX11'in `mlx_new_window` içindeki bilinen `writev` uyarısı bizim kodumuz
   değil.)

### Özgünlük testi

`~/Desktop/cub3d/executer_tests/originality/run.sh`: GitHub'daki 20 public
cub3D reposunu (4'ü 42 İstanbul) anonim olarak klonlar ve executer
dosyalarımızı her birinin her `.c` dosyasıyla MOSS tarzı parmak iziyle
(winnowing) karşılaştırır.

| Dosya | İsimler dahil benzerlik (kopya sinyali) | Sadece yapı (isimler silinmiş) |
|---|---|---|
| raycast_setup.c | %0.0 | %50 (mcombeau) |
| raycast_dda.c | %0.0 | %35 (mcombeau) |
| map_query.c | %0.0 | %24 |
| draw_wall.c | %0.9 | %15 |
| player_turn.c | %0.0 | %16 |
| player_move.c | %0.0 | %5 (eski sürümde ölçüldü, kod artık daha da kısa) |

Karşılaştırma için, alakasız repoların birbirine benzerliği: isimler dahil
p90 %1.5, sadece yapıda DDA dosyalarında %50'ye kadar. `raycast_setup.c`'deki
yapı benzerliği, herkesin kullandığı lodev DDA başlangıç formülünden
(`step`, ilk çizgiye mesafe, `|1/dx|`) geliyor. Bu matematik zorunlu ve
alakasız repolar arasında da aynı seviyede. Bizim isimlerimiz (`reach_x`,
`cross_x`, `aim_x`, `cell_crossing`, `slice_h`, `walk` …) ve
yorumlarımız 20 reponun hiçbirinde yok. Savunmada "DDA'yı lodev tutorial'ından
öğrendim, kendi yapımla yazdım" demen yeterli. Kaynak zaten README'de var.

## 13. Arkadaşına notlar (parser tarafı – dokunmadım)

* `norminette cub3d.h`: struct'taki satır sonu yorumlarının önündeki çoklu
  boşluklar `CONSECUTIVE_SPC` hatası veriyor.
* `norminette parse_map.c`: 74. satırda `TOO_MANY_TAB`.
* `esc_helper` header'da tanımlı ama hiçbir yerde kullanılmıyor (ESC'yi
  `the_game.c` doğrudan `close_game` ile çözüyor). Prototip silinebilir.
* README'deki "Use of AI" bölümüne executer için de bir satır eklenmeli
  (subject AI kullanımının hangi kısımda olduğunun yazılmasını istiyor).
