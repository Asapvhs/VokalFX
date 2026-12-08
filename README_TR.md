# VokalFX - Backing vokal multi-efekt plugini

Zincir sirasi: EQ (low cut/low/presence) -> Distortion -> Chorus -> Flanger -> Delay -> Reverb -> Air

## Setup.exe'yi bulutta uretme (bilgisayarina bir sey kurman gerekmez)

1. https://github.com adresinde ucretsiz hesap ac.
2. Sag ustte "+" > "New repository" > isim: `VokalFX` > "Create repository".
3. Acilan sayfada "uploading an existing file" baglantisina tikla.
4. Bu klasorun ICINDEKI her seyi (Source, installer, .github klasorleri, CMakeLists.txt vs.)
   surukleyip birak. Klasorun kendisini degil, icindekileri.
   NOT: `.github` gizli klasor sayilabilir; Windows'ta Gorunum > Gizli ogeler secenegini ac.
5. "Commit changes" de.
6. Ustteki "Actions" sekmesine gir. "Build VokalFX" calisiyor olmali (yaklasik 10-15 dk).
7. Yesil tik olunca ilgili calismaya tikla, en altta "Artifacts" bolumunden
   `VokalFX-Setup` dosyasini indir, zip'ten cikar, `VokalFX_Setup.exe`'yi calistir.
8. FL Studio: Options > Manage plugins > Find plugins. Plugin "Installed > Effects" altinda gorunur.
   Bir mixer kanalinin efekt slotuna ekle.

Windows "bilinmeyen yayinci" uyarisi verirse: "Ek bilgi" > "Yine de calistir".
