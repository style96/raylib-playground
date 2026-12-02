# Raylib Playground — Yapılacaklar

- [ ] SmartSpectra kamera takibini 8 saniyelik zorluk kuralına bağla. `Poll()` göz kırpma olayını bildiriyor. `SmartSpectraSource` üzerinden geçerli göz takibi durumunu da `Application` aracılığıyla `DinoGame`'e ilet. Yüz veya göz takibi kaybolduğunda sayacı sıfırla. Takip geri geldiğinde süreyi baştan say ve zorluğu ancak gözlerin açık olduğu kesintisiz 8 saniye sonunda azalt.


# ESP32 Migration
|        Konu        |                               Önerim                              |
|:------------------:|:-----------------------------------------------------------------:|
| Alpha mask         | Packed bitmask kullan                                             |
| Dynamic allocation | Oyun döngüsü içerisinde azalt                                     |
| std::vector        | Gerektiğinde reserve() kullan                                     |
| Obstacle sayısı    | Üst sınır belirle                                                 |
| PNG dosyaları      | Önceden dönüştürülmüş sprite verilerini değerlendir               |
| Renk formatı       | RGB565 formatını değerlendir                                      |
| Floating point     | Başlangıçta koru, ölçüm sonucuna göre optimize et                 |
| Rendering          | Full-screen redraw yerine dirty rectangle yaklaşımını değerlendir |
| Logging            | Kapatılabilir hale getir                                          |
| Resolution         | Sabit Raylib pencere boyutuna bağımlı olma                        |

Refactoring roadmap

- [ ]  Math Types
Kendi Vec2 ve Rect tiplerini oluştur.
- [ ]  Collision Decoupling
Obstacle ve Raylib bağımlılıklarını kaldır.
- [ ]  Unit Tests
Raylib olmadan collision testlerini çalıştır.
- [ ]  Renderer Abstraction
IRenderer interface'ini oluştur.
- [ ]  Asset Management
Texture ownership'i platform katmanına taşı.
- [ ]  Input Abstraction
Keyboard, SmartSpectra ve GPIO input'larını ayır.
- [ ]  Game Loop
Update ve Render işlemlerini platformdan ayır.
- [ ]  Build System
Core ve platform target'larını ayır.
- [ ]  Headless Test
Raylib olmadan game logic'i derle ve test et.
- [ ]  ESP32 Port
AdafruitRenderer implementasyonunu geliştir.

# Architecture Example

![Architecture](image.png)

# How to use codex as Tech Lead

- Genel ilerleme kontrolü

Review my latest changes against the refactoring roadmap. Do not modify any files.



- Son değişiklikleri inceleme

Review my uncommitted changes. Identify architectural issues, potential regressions, and unnecessary dependencies.



- Sıradaki geliştirme

Based on the current roadmap status, recommend my next refactoring task. Explain the reasoning without implementing it.



- Bağımlılık analizi

Perform a read-only dependency analysis. Identify direct and transitive Raylib dependencies in the game core.



- Embedded uyumluluk kontrolü

Review the current implementation from an embedded systems perspective, specifically for future ESP32 portability.



- Mimari karar değerlendirmesi

Challenge my latest architectural decisions. Compare alternative approaches and explain their trade-offs.



- Faz tamamlama kontrolü

Verify whether the current roadmap phase is actually completed. Identify missing requirements and acceptance criteria.