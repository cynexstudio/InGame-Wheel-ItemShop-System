# InGame Wheel & ItemShop System
## Oyun Ici Cark ve ItemShop Sistemi

![C++](https://img.shields.io/badge/C++-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)
![Python](https://img.shields.io/badge/Python-3670A0?style=for-the-badge&logo=python&logoColor=ffdd54)
![MySQL](https://img.shields.io/badge/MySQL-4479A1?style=for-the-badge&logo=mysql&logoColor=white)

Bu paket, `ENABLE_ITEMSHOP` define'i ile ayrilmis oyun ici ItemShop ve Wheel of Fortune sistem exportudur. Sistem; oyuncunun oyun icinden itemleri kategori/sub kategori yapisiyla incelemesi, teklifleri ve sicak urunleri gormesi, satin alma akislarini kullanmasi ve cark sistemi uzerinden odul kazanmasi uzerine kuruludur.

Paket client pack, client source, server source, SQL tablo yapilari, locale satirlari ve opsiyonel `max_sell_count` eklentisiyle birlikte gelir. Mevcut Metin2 tabanli client/server source agaclarina patch mantigiyla entegre edilmesi hedeflenmistir.

## Klasor Yapisi

```text
InGame Wheel & ItemShop System
├─ 01. Svn
│  ├─ Client
│  │  ├─ Eterlib
│  │  ├─ EterPyhonLib
│  │  └─ UserInterface
│  └─ Server
│     ├─ common
│     ├─ db
│     └─ game
├─ 02. Client
│  ├─ d
│  │  └─ ymir work/ui/game/ishop
│  ├─ icon
│  │  └─ ishop
│  ├─ locale
│  └─ root
├─ 03. Server
│  ├─ mysql
│  └─ locale
└─ Added
   ├─ ItemShop-Tutorial.txt
   └─ max_sell_count
```

Paket bu haliyle `134` dosyadan olusur.

## Sistem Mimarisi

Client source tarafindaki ana parcaciklar:

```text
01. Svn/Client/UserInterface/PythonNetworkStream.cpp
01. Svn/Client/UserInterface/PythonNetworkStream.h
01. Svn/Client/UserInterface/PythonNetworkStreamPhaseGame.cpp
01. Svn/Client/UserInterface/PythonItemModule.cpp
01. Svn/Client/UserInterface/PythonApplicationModule.cpp
01. Svn/Client/UserInterface/packet.h
01. Svn/Client/UserInterface/Locale_inc.h
```

Server source tarafindaki ana parcaciklar:

```text
01. Svn/Server/common/service.h
01. Svn/Server/common/tables.h
01. Svn/Server/db/ClientManager.cpp
01. Svn/Server/db/ClientManager.h
01. Svn/Server/db/ClientManagerBoot.cpp
01. Svn/Server/game/char.cpp
01. Svn/Server/game/char_manager.cpp
01. Svn/Server/game/cmd_general.cpp
01. Svn/Server/game/input_db.cpp
01. Svn/Server/game/input_main.cpp
01. Svn/Server/game/item.cpp
01. Svn/Server/game/packet.h
```

Pack tarafindaki ana pencere:

```text
02. Client/root/uiitemshop.py
```

Bu dosya ItemShop ana panelini, kategori/sub kategori akisini, banner yonlendirmelerini, satin alma pencerelerini, satin alma gecmisini, teklif/sicak urun gosterimlerini ve cark arayuzunu yonetir.

## Define ve Bagli Sistemler

Zorunlu ana define:

```cpp
#define ENABLE_ITEMSHOP
```

Client Python tarafinda sistem `app.ENABLE_ITEMSHOP` kontroluyle acilir. Bu nedenle client source ve Python pack tarafindaki degisikliklerin birlikte uygulanmasi gerekir.

Sistemin tam calismasi icin birlikte entegre edilmesi gereken parcaciklar:

```text
Client source packet/bindingleri     -> PythonNetworkStream, PythonItemModule, PythonApplicationModule
Client Python UI                     -> uiitemshop.py, game.py, interfacemodule.py, uitaskbar.py, uitooltip.py
Client UI assetleri                  -> d/ymir work/ui/game/ishop
Server packet ve command akisi       -> packet.h, cmd_general.cpp, input_main.cpp, input_db.cpp
DB kaliciligi                        -> ishop_data, ishop_log tabloları
Locale satirlari                     -> locale_game.txt, locale_string.txt
```

## 01. Svn Icerigi

### Client Source

`01. Svn/Client` klasoru, client source tarafinda gerekli C++ patch dosyalarini icerir. `Locale_inc.h` tarafinda `ENABLE_ITEMSHOP` define'i aktif edilmelidir.

### Server Source

`01. Svn/Server` klasoru common, db ve game source tarafinda gerekli patch dosyalarini icerir. Paket, mevcut source agacina direkt kopyalamaktan cok karsilastirma/merge mantigiyla uygulanmalidir.

## 02. Client Icerigi

### Root

```text
02. Client/root/uiitemshop.py
02. Client/root/game.py
02. Client/root/interfacemodule.py
02. Client/root/uitaskbar.py
02. Client/root/uitooltip.py
02. Client/root/ui.py
```

`uiitemshop.py` icinde kategori verileri, banner verileri, web sitesi linki, cark gorsel yolu ve cark odul listeleri bulunur.

### Gorseller ve Ikonlar

```text
02. Client/d/ymir work/ui/game/ishop
02. Client/icon/ishop
```

Bu klasorler eksik olursa ItemShop paneli veya cark penceresi acilirken gorsel yukleme hatalari alinabilir.

### Locale

```text
02. Client/locale/locale_game.txt
02. Client/locale/locale_string.txt
```

Bu dosyalar mevcut locale dosyalarinin yerine kontrolsuzce atilmamalidir. Icerikler patch mantigiyla kendi locale dosyalarina eklenmelidir.

## 03. Server Icerigi

SQL dosyalari:

```text
03. Server/mysql/ishop_data.sql
03. Server/mysql/ishop_log.sql
03. Server/ishop_data.sql
```

`ishop_data` tablosu urun, kategori, fiyat, indirim, stok ve item bilgilerini saklar. `ishop_log` tablosu satin alma gecmisi icin kullanilir.

Dikkat: SQL dump dosyalarinda `DROP TABLE IF EXISTS` satirlari bulunur. Canli veritabaninda calistirmadan once mutlaka yedek alinmali veya dosyalar proje ihtiyacina gore duzenlenmelidir.

## Added Icerigi

```text
Added/ItemShop-Tutorial.txt
Added/max_sell_count
```

`ItemShop-Tutorial.txt` kategori/sub kategori, banner, item ekleme ve cark konfigurasyonuna dair notlari icerir. `max_sell_count` klasoru urun bazli maksimum satis limiti icin opsiyonel eklentidir.

## Kurulum Sirasi

1. Server `service.h` ve client `Locale_inc.h` tarafinda `ENABLE_ITEMSHOP` define'ini aktif et.
2. `01. Svn/Client` altindaki client source patchlerini kendi client source agacina merge et.
3. `01. Svn/Server` altindaki common/db/game patchlerini kendi server source agacina merge et.
4. Client pack tarafinda `02. Client/root`, `02. Client/locale`, `02. Client/icon` ve `02. Client/d` iceriklerini ilgili pack dizinlerine ekle.
5. `03. Server/mysql` altindaki SQL dosyalarini temiz kurulum veya yedekli migration mantigiyla uygula.
6. `Added/ItemShop-Tutorial.txt` icindeki kategori, banner, item ve cark odul ayarlarini kendi projen icin duzenle.
7. Test sunucusunda ItemShop acilisini, item satin alma akisini, cark odul akisini ve log kayitlarini kontrol et.

## Notlar

- Bu export mevcut source yapisina gore merge edilmelidir; dosyalari direkt ezmek farkli fork yapilarinda hata olusturabilir.
- Item vnumlari, coin para birimi, fiyatlar, indirimler ve cark odul havuzu proje ihtiyacina gore degistirilmelidir.
- UI asset pathleri `d:/ymir work/ui/game/ishop/` yapisina gore hazirlanmistir.
- Public paylasimda proje/marka bilgileri Cynex Studio olarak temizlenmistir.

## Branding

Maintained by **Cynex Studio**.

Website: [cynexwork.com.tr](https://cynexwork.com.tr)

## License

All rights reserved. This repository is shared for portfolio and integration reference purposes unless a separate license is provided.
