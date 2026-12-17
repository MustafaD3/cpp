CPP MODULE 06 - KULLANIM VE SAVUNMA NOTLARI

Hedef: subject v8.1 ve verilen değerlendirme formundaki ex00, ex01, ex02.
Kaynak kod C++98; STL container/algorithm ve harici kütüphane kullanılmaz.

DERLEME (Linux / macOS / Ubuntu WSL)

Her egzersiz kendi dizininde bağımsız derlenir:
  cd ex00 && make
  ./convert 42.0f
  ./convert nan
  ./convert a
  ./convert "'7'"

  cd ../ex01 && make
  ./serializer

  cd ../ex02 && make
  ./identify

Her Makefile: all, clean, fclean, re.
Derleyici: c++; bayraklar: -Wall -Wextra -Werror -std=c++98.
Header bağımlılıkları Makefile'da açıkça listelenir. Değişiklik yoksa yeniden link yapılmaz.

EX00 - SCALARCONVERTER

Tek public metot: static void convert(const std::string &literal).
Canonical üyeler private olduğu için kullanıcı sınıfı oluşturamaz/kopyalayamaz.
Yardımcı fonksiyonlar .cpp dosyasındaki anonim namespace içindedir.

Önce literal türü bulunur, sonra string doğrudan o türde okunur.
Diğer sonuçlar kaynak değerden açık static_cast ile üretilir.
Örneğin 16777217.0f önce float olarak 16777216 değerine yuvarlanır;
int ve double sonuçları da bu gerçek float değerinden gelir.

Desteklenen girdiler:
  - Tek yazdırılabilir karakter; ayrıca 'a' gibi basit tırnaklı karakter.
  - İşaretli/işaretsiz ondalık int.
  - Ondalık noktalı veya e/E üslü double; sonuna f eklenirse float.
  - nan, nanf, +inf, -inf, +inff, -inff.
  - Baştaki sıfırlar ondalık kabul edilir; hex/octal gösterim yorumlanmaz.

42f geçerli C++ float literal olmadığı için reddedilir; 42.0f kullanılır.
Birden fazla karakterli metin, sayıya eklenmiş çöp, baş/son boşluk reddedilir.
Tek boşluk, karakter girdisi olarak geçerlidir.
Kaynak türde temsil edilemeyen literal için dört sonuç da impossible olur.
Örnek: 2147483648 int aralığı dışındadır; 2147483648.0 ise double girdidir
ve temsil edilebilir hedeflere dönüştürülebilir.

NaN/sonsuzluk integer türlere cast edilmez. Sonlu değerler integer/char
aralığına, sıfıra doğru kesilmiş değerleri üzerinden kontrol edilerek çevrilir.
Char sınırları numeric_limits<char> ile platformdan alınır; yazdırılabilirlik
isprint'e unsigned char verilerek kontrol edilir.
Float taşmasında yalnız float sonucu impossible olur.
Float/double çıktısında .0 ve float için f eki bulunur; büyük/küçük değerlerde
bilimsel gösterim kullanılabilir. Hassas çıktı gerçek ikili yuvarlamayı gösterebilir.

EX01 - SERIALIZER

Data içinde id, name ve score alanları bulunur; canonical form uygulanır.
Serializer dışarıdan oluşturulamaz. Tam iki reinterpret_cast kullanılır:
  Data* -> uintptr_t -> Data*
uintptr_t için <stdint.h> kullanılır; C++11 <cstdint> kullanılmaz.

Bu işlem nesnenin içeriğini dosyaya kaydetmez: yalnız adresi integer olarak
taşır. Geri dönüşen pointer aynı canlı nesneyi gösterir. Nesne öldükten sonra
bu adresi dereference etmek geçerli değildir. main aynı pointer, veri okuma,
geri gelen pointer üzerinden değişiklik ve null round trip gösterir.

EX02 - IDENTIFY REAL TYPE

Base yalnız public virtual destructor tanımlar. A/B/C boş türemiş sınıflardır.
generate() rand ile A/B/C seçer, new ile oluşturur; random seed yalnız bir kez
kurulur. Her random nesne main'de Base* üzerinden delete edilir.

Pointer overload başarısız dynamic_cast sonucunu NULL ile karşılaştırır.
Reference overload yalnız reference cast ve try/catch kullanır; pointer yoktur.
Başarısız reference cast exception fırlattığından catch (...) kullanılır;
typeinfo başlığına ihtiyaç yoktur. Tanınmayan Base ve null pointer için
Unknown type yazılır. Null pointer hiçbir zaman dereference edilmez.

TESTLER

Proje kökünde:
  python3 tests/run_tests.py

Test betiği Python 3, GNU make ve sanitizer destekli c++ gerektirir.
Harici Python paketi gerekmez. Her egzersizi derler; Makefile hedefleri,
header bağımlılıkları, örnek çıktılar, sayısal sınırlar, hatalı girdiler,
250 deterministik sayısal vaka, constructor erişimi, header bağımsızlığı,
serialization ve type identification kontrol edilir. Son kontrolde float/double
üst sınırları, en küçük normal/subnormal değerler, tüm yazdırılabilir ASCII
girdileri ve main.cpp dosyalarından bağımsız API testleri eklendi. 1000 rastgele
nesne üzerinde pointer/reference eşleşmesi ve silme işlemleri de doğrulanır.
Ek derlemeler -pedantic-errors, AddressSanitizer, UndefinedBehaviorSanitizer
ve float-cast-overflow ile yapılır; leak detection aktiftir.

Teslim kaynakları ex00/, ex01/, ex02/ dizinlerindedir. tests/ ve bu açıklama
yardımcı dosyalardır; egzersizler bunlar olmadan da derlenir.
Savunmada cast farklarını, float yuvarlamasını, pointer ömrünü ve virtual
destructor gerekliliğini açıklayabilmek için kaynakları inceleyin.
