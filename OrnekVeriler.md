# Ders Kayıt ve Not Sistemi – Örnek Veriler

**Hazırlayan** Emirhan Ulusu · 20.12.2026

Bu tablolar, Bilgisayar Mühendisliği bölümünde program ilk açıldığında görülen verileri gösterir. Hesaplar ve şifreler yalnızca yerel proje demosu içindir.

## Öğretim elemanları

| Kullanıcı ID | Ad soyad | Kullanıcı adı | Örnek şifre | Verdiği dersler |
|---:|---|---|---|---|
| 201 | Dr. Mehmet Yılmaz | `myilmaz` | `12345` | 101, 103 |
| 202 | Doç. Dr. Elif Şahin | `esahin` | `12345` | 102, 104 |

## Öğrenciler

| Kullanıcı ID | Ad soyad | Kullanıcı adı | Örnek şifre | Kayıtlı dersler | Toplam kredi | Maksimum kredi |
|---:|---|---|---|---|---:|---:|
| 152120231001 | Ali Kaya | `akaya` | `12345` | 101, 104 | 8 | 30 |
| 152120231002 | Ayşe Demir | `ademir` | `12345` | 101, 102, 103 | 12 | 30 |
| 152120231003 | Can Öztürk | `cozturk` | `12345` | 102 | 5 | 30 |
| 152120231004 | Zeynep Arslan | `zarslan` | `12345` | 103 | 3 | 30 |
| 152120231005 | Mert Aydın | `maydin` | `12345` | 104 | 4 | 8 |

## Dersler

| Ders ID | Ders adı | Öğretim elemanı | Kredi | Kayıtlı / Kapasite | Durum | Notlandırma |
|---:|---|---|---:|---:|---|---|
| 101 | Nesne Tabanlı Programlama I | Mehmet Yılmaz | 4 | 2 / 30 | Kesinleşti | Harf |
| 102 | Veri Yapıları | Elif Şahin | 5 | 2 / 2 | Açık | Harf |
| 103 | Mesleki İngilizce | Mehmet Yılmaz | 3 | 2 / 30 | Açık | Geçti/Kaldı |
| 104 | Ayrık Matematik | Elif Şahin | 4 | 2 / 30 | Açık | Harf |

## Değerlendirmeler

Her hücrede önce programdaki değerlendirme adı, ardından C++ sınıfı ve ağırlık yer alır.

| Ders ID | 1. değerlendirme | 2. değerlendirme | 3. değerlendirme | Toplam |
|---:|---|---|---|---:|
| 101 | Midterm (`Exam`) %30 | Homework (`Homework`) %20 | Final (`Exam`) %50 | %100 |
| 102 | Vize (`Exam`) %30 | Proje (`Project`) %30 | Final (`Exam`) %40 | %100 |
| 103 | Quiz (`Exam`) %30 | Ödev (`Homework`) %30 | Sunum (`Project`) %40 | %100 |
| 104 | Vize (`Exam`) %40 | Ödev (`Homework`) %10 | Final (`Exam`) %50 | %100 |

101, 102 ve 104 kodlu derslerde finalden en az 40 puan almak gerekir. 101 ve 104’te ödevler 10, 103’te ise 100 üzerinden değerlendirilir. 102’de projeye en fazla 10 ek puan verilebilir. 103’te sunuma ek puan verilmez.

## Notlandırma örnekleri

**Harf notu (`LetterGrading`)** 101, 102 ve 104 kodlu derslerde kullanılır. 101’in kesinleşmiş sonuçları aşağıdadır.

| Öğrenci | Midterm / 100 | Homework / 10 | Final / 100 | Ortalama | Harf |
|---|---:|---:|---:|---:|---|
| Ali Kaya | 70 | 8 | 60 | 67,00 | DC |
| Ayşe Demir | 85 | 10 | 35 | 63,00 | FF |

Ali’nin ödev puanı 100 üzerinden 80’e karşılık gelir. Ağırlıklı ortalaması 70 × 0,30 + 80 × 0,20 + 60 × 0,50 = 67 olur. Ayşe’nin ortalaması 63 olsa da final puanı 40’ın altında kaldığı için harf notu FF olur.

**Geçti/Kaldı (`PassFailGrading`)** 103 kodlu derste kullanılır. Asgari koşulları sağlayan ve ortalaması en az 60 olan öğrenci YT, diğer öğrenciler YZ alır.

## Kayıt denemeleri

| Hesap | İşlem | Beklenen sonuç |
|---|---|---|
| `akaya` | 103’e kaydol | Toplam kredi 8’den 11’e çıkar. |
| `akaya` | 103’e yeniden kaydol | Tekrar kayıt reddedilir. Kredi 11’de kalır. |
| `akaya` | 103’ü bırak | Toplam kredi 8’e döner. |
| `akaya` | 102’ye kaydol | İki kontenjan da dolu olduğu için kayıt reddedilir. |
| `maydin` | 102’ye kaydol | 4 + 5 = 9 kredi, 8 kredi sınırını aştığı için kayıt reddedilir. |

102’de iki farklı uyarı görülür. Sistem önce kredi sınırını denetler. Ali bu kontrolden geçip kapasite uyarısı alır. Mert ise kredi kontrolünde durur.
