# Gemi Savaşı Oyunu (C++)

Bu C++ projesinde klasik bir **Battleship (Amiral Battı)** oyunu konsol üzerinden oynanabilir şekilde geliştirilmiştir.

## Özellikler

- 10x10 oyun tahtası
- Gemilerin yön ve konum bilgisini girerek yerleştirme
- Kullanıcının saldırı yaparak gemileri bulması
- Her saldırı sonrası `aimBoard` çıktısı ve güncel durum
- Tüm gemiler vurulunca oyun sona erer

## Derleme ve Çalıştırma

```bash
g++ main.cpp -o ship-game
./ship-game
```

1stships.txt ve 2ndaim.txt geçici dosyalar olarak otomatik oluşturulur ve oyun sonunda silinir.