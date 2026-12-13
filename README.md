# RobotLab3D

**A 3D reinforcement learning sandbox for designing, training and observing physically simulated robots.**

[English](#english) · [Türkçe](#türkçe) · [Download current V37 code and application (ZIP)](https://github.com/hikayeciadam64-dev/RobotLab3D/archive/refs/heads/main.zip)

![Version](https://img.shields.io/badge/version-V37-blue)
![Platform](https://img.shields.io/badge/platform-Windows%20x64-blue)
![Language](https://img.shields.io/badge/language-C-informational)
![Status](https://img.shields.io/badge/status-experimental-orange)

## English

RobotLab3D is an experimental desktop simulator written in C, using MuJoCo for physics and raylib for rendering. Its agents learn motor control through reinforcement learning instead of following predefined walking animations. Design new bodies, observe their training, compare learned policies and run repeatable experiments.

The current application interface is **Turkish**. This README provides English and Turkish documentation; English in-app localization is not yet included.

### Features

| Area | Capabilities |
| --- | --- |
| Learning | Standard PPO or PPO with a GRU recurrent network; independent policies for each robot |
| Simulation | 100 m track, equal 3 m lanes, collisions and up to 10 racers (6 built-in and 4 custom) |
| Robot workshop | Custom body templates, motorized limbs, posture, colors and cosmetic accessories |
| Part editor (V37) | Add up to 24 physical shapes per robot; edit dimensions, position, rotation, mass and color; resize existing body parts |
| Monitoring | Training history, neural network/motor inspection, race results and individual training controls |
| Experiments | Archived-policy races, seeded independent training runs, and body evolution |
| Environments | Track, ice, grass, sand, slopes, uneven ground and obstacles, with gravity and wind settings |
| Persistence | Automatic saves, policy archives, separate PPO/GRU checkpoints and CSV experiment output |

Physical modifications affect mass, inertia and collisions. V37's part editor preserves existing learned weights and training history, although altered bodies may need further training. Changing a custom robot's core design or reward settings may create a separate training profile.

### Screenshots

![RobotLab3D menu screenshot](Menu27.png)

![RobotLab3D neural network monitor screenshot](Monitor27.png)

![RobotLab3D experiment screenshot](Deney30.png)

These screenshots are bundled with the repository and originate from earlier development versions (V27/V30).

### Quick start — Windows x64

1. Open the repository's [Code menu](https://github.com/hikayeciadam64-dev/RobotLab3D) and select **Download ZIP**, or use the download link above.
2. Extract the entire archive into a writable folder. Keep the executable, DLL, XML models and other required files together.
3. Launch `RobotLab3D.exe`. The separately bundled `Klasik.exe` is an older four-robot version.
4. Select standard PPO (1) or PPO + GRU (2), choose one or two training environments per robot, and press Enter.
5. Use Esc to open the laboratory or robot workshop. Space pauses the simulation; drag the mouse to rotate the camera and scroll to zoom.

The repository contains saved training data, so the program may restore existing policies rather than start from scratch. Back up the full application directory before changing or removing training files. For fresh training experiments, use the laboratory's scientific experiment mode.

Training runs on the CPU. If performance is poor, select one environment per robot.

**Build and security note:** The included Windows x64 executable is self-signed according to the project's test report. Windows startup and performance have not been independently verified in that report. Do not bypass security warnings for a binary you do not trust. The repository includes C sources but does not currently provide a reproducible build script or complete dependency setup instructions.

### How learning works

- **Standard PPO:** 32-neuron network as documented in the project guide.
- **PPO + GRU:** 128-neuron initial layer and 64-unit GRU; decisions every 40 ms and backpropagation over 10 consecutive decisions.
- Each update collects four trials per robot, sequentially or two at a time depending on the selected mode.
- Training trials use isolated single-robot physics environments; the visible race uses a shared physics world. Visible race trajectories are not directly collected as training data.
- Reward signals encourage forward movement and, where appropriate, balance while penalizing undesirable movement, leaving the track and excessive motor effort.

### Repository guide

| Path | Purpose |
| --- | --- |
| [Lab.c](Lab.c), [Memory.c](Memory.c) | Application entry points and simulator UI |
| [brain.h](brain.h), [ppo.h](ppo.h), [gru.h](gru.h) | Agent learning and neural networks |
| [school.h](school.h), [field.h](field.h) | Training environments and experiments |
| [studio34.h](studio34.h), [partsUI37.h](partsUI37.h) | Workshop and V37 part editor |
| [storage.h](storage.h) | Checkpoint persistence and migration |
| XML files | MuJoCo physics models |
| BIN / RBT files | Saved training state, archives and robot designs |
| [Oku.txt](Oku.txt) | Full Turkish user guide |
| [Checks37.txt](Checks37.txt) | V37 test notes |

### Development and limitations

This is an experimental project, not a validated robotics research benchmark. The test notes report Linux physics and learning tests with MuJoCo 3.3.7, checkpoint migration tests, and automated UI checks. They also describe a stress test involving 10 robots, 240 attached parts and 341 motors. These results do not guarantee performance or successful learning on every body design or computer.

Potential future work includes English interface localization, reproducible builds, more environments and additional competitive game modes. These are not advertised as current V37 features.

See [CHANGELOG.md](CHANGELOG.md) for version notes and [CONTRIBUTING.md](CONTRIBUTING.md) for contribution guidelines.

Bug reports and suggestions are welcome in [GitHub Issues](https://github.com/hikayeciadam64-dev/RobotLab3D/issues). Please include the version, reproduction steps and relevant error output, without personal information.

---

## Türkçe

**RobotLab3D**, fizik tabanlı robotların tasarlanabildiği, eğitilebildiği ve gelişimlerinin izlenebildiği deneysel bir 3B pekiştirmeli öğrenme simülatörüdür. C diliyle geliştirilmiştir; fizik için MuJoCo, çizim için raylib kullanır. Robotların motor hareketleri hazır animasyonlarla değil, ödül sinyalleriyle eğitilen sinir ağlarıyla belirlenir.

### Özellikler

- Standart PPO ve hafızalı PPO + GRU eğitim seçenekleri.
- 100 metrelik pist, eşit 3 metrelik şeritler, 6 hazır robot ve 4 ek özel robot.
- Robot atölyesi: gövde, motorlu uzuvlar, duruş, renk ve estetik düzenlemeler.
- V37 parça editörü: robot başına 24 fiziksel ek; kutu, elipsoit, üçgen prizma ve silindir. Boyut, kütle, konum, dönüş ve renk ayarları.
- Parça düzenlemelerinde mevcut ağ ağırlıklarının ve eğitim geçmişinin korunması; yeni fiziksel dengeye uyum için ek eğitim gerekebilir.
- Gelişim grafikleri, sinir ağı ve motor inceleme ekranı, yarış sonuçları ve eğitim kontrolü.
- Arşiv yarışları, tekrarlanabilir tohumlu bilimsel deneyler ve gövde evrimi.
- Buz, çim, kum, eğimli ve engebeli zeminler; rüzgâr ve yer çekimi ayarları.
- Otomatik kayıt, ayrı PPO/GRU kayıtları ve CSV deney sonuçları.

### Kurulum ve kullanım

1. [ZIP dosyasını indir](https://github.com/hikayeciadam64-dev/RobotLab3D/archive/refs/heads/main.zip).
2. Arşivin tamamını yazılabilir bir klasöre çıkar. DLL, XML ve diğer gerekli dosyaları uygulamayla aynı yerde tut.
3. `RobotLab3D.exe` dosyasını aç.
4. Standart PPO veya PPO + GRU seç; robot başına bir ya da iki eğitim ortamı belirle ve Enter ile başlat.
5. Esc ile menüyü, Boşluk ile duraklatmayı kullan. Fareyle kamerayı döndür, tekerlekle yakınlaş.

Depoda önceki eğitim kayıtları bulunmaktadır. Yeni indiren kullanıcı da mevcut eğitimden devam edebilir. Kayıt dosyalarında değişiklik yapmadan önce tüm klasörü yedekle. Sıfırdan eğitim karşılaştırması için Laboratuvar → Deneyler → Bilimsel deney modunu kullanabilirsin.

Eğitim CPU üzerinde yapılır. Performans düşerse robot başına tek ortam seçeneğini dene.

Ayrıntılı kullanım kılavuzu: **[Oku.txt](Oku.txt)**. V37 test sonuçları: **[Checks37.txt](Checks37.txt)**.

### Geliştirme durumu

Uygulamanın mevcut arayüzü Türkçedir. İngilizce arayüz ve yeniden üretilebilir derleme talimatları henüz sunulmamaktadır. Windows x64 sürümü derlenmiştir; proje test notlarına göre fizik ve kayıt testleri Linux üzerinde yapılmış, Windows üzerinde açılış ve performans testi yapılmamıştır. Kendinden imzalı çalıştırılabilir dosyayı kullanmadan önce güvenilirliğini değerlendir; güvenlik uyarılarını bilinçsizce atlama.

Hata bildirimleri ve öneriler: [Issues](https://github.com/hikayeciadam64-dev/RobotLab3D/issues).

---

## License / Lisans

Original RobotLab3D source code, to the extent owned by the project's copyright holders and available for licensing, is licensed under the [Apache License 2.0](LICENSE). Third-party code and redistributed libraries retain their respective licenses; see [third-party notices](LICENSES_THIRD_PARTY.md) and the [raylib Zlib license](raylib-LICENSE.txt). This statement does not relicense third-party components or separately licensed assets.

RobotLab3D'nin hak sahiplerine ait ve lisanslanabilir özgün kaynak kodu [Apache License 2.0](LICENSE) kapsamında sunulur. Üçüncü taraf kodları, kütüphaneleri ve ayrı lisanslı varlıklar kendi lisanslarına tabidir; [üçüncü taraf bildirimleri](LICENSES_THIRD_PARTY.md) ve [raylib Zlib lisansı](raylib-LICENSE.txt) korunmuştur.

### Dependencies / Kullanılan kütüphaneler

- [MuJoCo](https://github.com/google-deepmind/mujoco) — physics simulation / fizik simülasyonu
- [raylib](https://github.com/raysan5/raylib) — rendering and application interface / çizim ve uygulama arayüzü
