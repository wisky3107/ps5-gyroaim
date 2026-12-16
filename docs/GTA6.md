# GyroAim cho GTA VI

Bản này thêm vào GyroAim gốc hai tính năng và một bộ preset cho GTA VI.

## Vì sao GTA cần nhiều hơn một bộ cài đặt

GTA vừa bắn súng vừa lái xe, và L2 làm hai việc khác nhau:

| | Đi bộ | Trong xe | Máy bay, trực thăng |
| --- | --- | --- | --- |
| L2 | ngắm | phanh, lùi | giảm tốc, hạ độ cao |
| Stick trái | đi lại | lái | nghiêng cánh, chúc hoặc ngóc mũi |
| Stick phải | camera, ngắm | camera | camera |

Nếu chỉ có một bộ cài đặt kiểu "gyro bật khi giữ L2", cứ phanh là camera quay
theo tay. Đó là lỗi mà các cấu hình Steam Input cho GTA V đã gặp. Vì vậy bản
này có **chế độ** (mode). Mỗi chế độ giữ cài đặt riêng, và bạn đổi chế độ ngay
trên tay cầm.

## Đổi chế độ bằng touchpad

Đặt **hai ngón** lên touchpad mà **không bấm xuống**:

- **Chạm nhanh** để đổi giữa đi bộ và xe.
- **Giữ khoảng nửa giây** để vào hoặc ra chế độ bay.

Game không nhận được lần chạm này, kể cả ngón nhấc sau cùng. Một ngón vẫn đi
vào game như bình thường, còn bấm touchpad vẫn mở bản đồ.

Mỗi lần đổi chế độ, tư thế tay cầm lúc đó được lấy làm vị trí nghỉ. Hãy cầm tay
cầm thẳng như khi lái bình thường lúc chạm. Trang portal có thêm thanh chế độ
(On foot / Vehicle / Flying) để đổi từ điện thoại. Bạn cũng có thể bật rung xác
nhận ("Pulse on a change"): chế độ 1 rung một lần, chế độ 2 rung hai lần, chế
độ 3 rung ba lần. Mặc định tính năng này tắt, vì để rung được phải chuyển tay
cầm sang chế độ motor kiểu cũ, và việc đó có thể làm haptics của game khác đi.

Mỗi game luôn bắt đầu ở chế độ 1 (đi bộ).

## Bộ preset `profiles/gta6/`

Các số liệu lấy từ những nguồn gyro được đánh giá tốt nhất: GyroWiki và
JoyShockMapper của Jibb Smart, cài đặt mặc định gyro của Fortnite, và các cấu
hình Steam Input cho GTA V và RDR2.

**Chế độ 1, đi bộ (`gta6.txt`)**

- Giữ L2 (ngưỡng 40/255) thì gyro ngắm với độ nhạy đầy đủ.
- Khi không giữ L2, gyro vẫn xoay camera ở **một nửa độ nhạy**
  (`look_scale=0.5`). Fortnite gọi kiểu này là "Always" với độ nhạy thấp hơn
  ngoài lúc ngắm. Nhờ vậy bạn nhìn quanh được bằng tay, và lúc bấm L2 tâm ngắm
  đã ở gần mục tiêu. Chuyển từ nhìn sang ngắm diễn ra liền mạch, không bị giật.
  - Stick phải vẫn hoạt động song song và không bao giờ bị gyro chiếm chỗ.
  - Chỉ chạy với các trục đọc theo tốc độ; trục kiểu giữ góc (lái xe) không
    tham gia. Rung theo tốc độ quay chỉ có khi ngắm.
  - Nếu thấy chiều lên xuống đánh nhau với việc GTA tự cân lại camera khi chạy,
    tắt "Tilting too, when not aiming" (`look_pitch=0`).
  - Muốn gyro chỉ chạy khi ngắm như trước, đặt "Gyro when not aiming" về 0.
  - Ô State trên portal hiện "looking" khi đang ở kiểu này.
- Quay ngang ra stick phải theo trục ⇆, nghiêng lên xuống ra stick phải theo
  trục ⇅.
- Độ nhạy 1.2 theo chiều ngang và 0.9 theo chiều dọc. Trục dọc thấp hơn một
  chút là cách các setup gyro tốt vẫn làm.
- Gia tốc x1 khi tay chậm, tăng dần lên x2 khi tay đạt 75 độ/giây. Đây là giá
  trị tham chiếu của Jibb Smart, cũng là mặc định của Fortnite.
- Tighten 5 độ/giây và smooth 6 độ/giây để lọc run tay nhưng giữ nguyên các cú
  flick.
- Không gian "player space", nên cầm tay cầm nghiêng thì camera vẫn quay ngang.

**Chế độ 2, xe (`gta6.m1.txt`)**

- Luôn bật, nên L2 chỉ còn là phanh. Camera không bị đụng tới.
- Nghiêng tay cầm như vô lăng để lái bằng stick trái theo trục ⇆, ở chế độ
  *giữ góc*. Nghiêng và giữ nguyên thì xe rẽ đều. Góc được đo theo trọng lực
  nên không bị trôi.
- Nghiêng khoảng 40° là đánh lái hết cỡ. 20–30° cho cảm giác gắt, 45–60° thì
  nhẹ nhàng hơn. Vùng chết quanh tâm là 5% (khoảng 2°).
- Không gắn trục nghiêng lên xuống, vì trên xe máy nó sẽ gây bốc đầu.

**Chế độ 3, bay (`gta6.m2.txt`)**

- Nghiêng trái phải để nghiêng cánh (stick trái ⇆, đánh hết cỡ ở 40°).
- Ngóc mũi tay cầm lên thì kéo stick về sau để ngóc mũi máy bay (stick trái ⇅,
  đánh hết cỡ ở 35°).

Hai file chế độ 2 và 3 chỉ ghi phần khác với chế độ 1. Vì vậy những gì bạn chỉnh
ở chế độ 1, như độ trôi gyro hay tốc độ camera, áp dụng cho mọi chế độ.

## Cài đặt

1. Build bản này (xem phần cuối) rồi cài app GyroAim (`PPSA99510`) lên máy.
   Chạy app và chọn **start the service**.
2. Chép preset lên máy qua FTP. Cần ftpsrv đang chạy ở cổng 2121.

   ```sh
   python tools/install-profile.py <IP máy PS5> gta6
   ```

   Lệnh trên ghi preset cho cả ba title ID của GTA VI là PPSA01547, PPSA29660
   và PPSA38500. Nếu bản của bạn có ID khác, thêm `--title PPSAxxxxx`. Muốn xem
   trước sẽ ghi những gì mà không ghi thật thì thêm `--dry-run`.
3. Mở GTA VI, rồi mở `http://<IP máy PS5>:6080` trên điện thoại. Thanh chế độ
   phải hiện ở đầu trang. Nếu game đã chạy từ trước khi chép preset, bấm
   **Reload from disk** trong mục Profile.

## Cài đặt trong game (quan trọng không kém)

Tên các mục dưới đây lấy từ hướng dẫn của cộng đồng (gta6data, retrobroker)
và chưa được kiểm chứng trên máy thật. Menu thực tế có thể khác một chút.
**Chỉnh xong những mục này rồi mới đo camera.** Bất cứ khi nào đổi một mục có
dấu ⟳, đo lại mục tương ứng.

**Settings → Controller**

| Mục | Nên đặt | Lý do |
| --- | --- | --- |
| Deadzone (Right Stick) ⟳ | Thấp nhất. Tăng một nấc nếu camera tự trôi | Deadzone càng nhỏ, chuyển động tay nhỏ càng không bị nuốt. Đo lại **Deadzone** sau khi đổi |
| Deadzone (Left Stick) | **Bằng đúng** số của stick phải | Chế độ xe dùng chung số deadzone đo được trên stick phải |
| Aim Acceleration ⟳ | 0 hoặc tắt | Gia tốc của game chồng lên gia tốc của gyro, và làm sai phép đo Turn rate |
| Look Acceleration | 0 hoặc tắt | Camera khi không ngắm do stick thật điều khiển; tắt cho dễ đoán |
| Aim Response Curve ⟳ | Kiểu tuyến tính nhất | Gyro được bù chính xác hơn khi đường cong gần thẳng. Đo lại **Curve** sau khi đổi |
| Aim Sensitivity (ngang, dọc) ⟳ | Cao, đặt hai trục bằng nhau | Tốc độ quay tối đa của game là trần của gyro, trần càng cao càng xoay được nhanh. Đo lại **Turn rate** sau khi đổi |
| Look Sensitivity | Tuỳ thích | Không ảnh hưởng gyro |

**Settings → Controller → DualSense**

| Mục | Nên đặt | Lý do |
| --- | --- | --- |
| Adaptive Triggers Vibration | Tắt | Đây là nguồn rung chính truyền vào gyro mỗi phát bắn |
| Adaptive Triggers Resistance | Thấp hoặc tắt | Cò nặng làm tay giật khi bóp |
| Vibration & Haptics Strength | Khoảng 50% | Giảm rung truyền vào gyro mà vẫn còn cảm giác |

Phần "Steadier while firing" vẫn lọc được nếu bạn giữ rung, nhưng giảm rung từ
gốc thì có thể hạ ngưỡng lọc xuống. Ví dụ "Ignore below, firing" còn 10 sẽ giúp
ghìm súng nhạy hơn.

**Settings → Gameplay → Combat**

| Mục | Nên đặt | Lý do |
| --- | --- | --- |
| Targeting | Free Aim, hoặc Partial | Kiểu khoá mục tiêu giật camera ngược lại tay. Jibb Smart khuyên tắt aim assist khi dùng gyro |
| Aim Assist Strength | Thấp | Như trên |
| Drive-By Assist | Tuỳ thích | Chế độ xe không dùng gyro cho camera |

**Settings → Camera → Comfort**

| Mục | Nên đặt | Lý do |
| --- | --- | --- |
| Weapon Sway | Tắt | Tâm tự lắc độc lập với tay thì gyro không bù được |
| Camera Shake, Camera Bob | Tắt hoặc thấp | Như trên |

Không cần đổi nút nào: L2 để ngắm, R2 để bắn, Cross vẫn là nhảy (game chỉ mất
Cross trong lúc đang đo), và touchpad vẫn mở bản đồ.

## Đo camera của game (mục "Measure the game's camera" trên portal)

Ba con số trong mục "The game's camera" quyết định gyro có chính xác hay
không. Preset đang để `max_turn` 300, `game_deadzone` 0.06 và `game_power`
1.0, cả ba đều là số đoán. Công cụ đo cho phép đo ngay trong game: stub tự đẩy
stick phải, còn bạn bấm **Cross** để đánh dấu. Trong lúc đo, game không nhận
được phím Cross nên nhân vật không nhảy.

Trước khi đo, tắt Aim Acceleration trong game, rồi đứng nhìn vào một vật dễ
nhận ra (cột đèn, góc nhà...). Đo theo thứ tự sau:

1. **Deadzone**: bấm nút Deadzone trên điện thoại, giữ L2 rồi bấm Cross. Stick
   bắt đầu nhích dần sang phải, mỗi 0,15 giây một nấc. Bấm Cross ngay khi thấy
   camera bắt đầu nhúc nhích. Công cụ tự trừ một nấc để bù thời gian phản xạ.
2. **Turn rate**: bấm Turn rate, giữ L2 rồi bấm Cross, camera sẽ quay với stick
   hết cỡ. Mỗi lần vật mốc đi qua tâm ngắm thì bấm Cross. Bấm tối đa năm lần;
   ba lần là đủ, sau đó bấm Cancel. Công cụ chỉ tính thời gian giữa lần đánh
   dấu đầu và cuối, nên thời gian phản xạ triệt tiêu nhau và đoạn camera đang
   tăng tốc lúc đầu không bị tính vào.
3. **Curve**: làm giống Turn rate, nhưng stick chỉ đẩy 55%. Công cụ so tốc độ
   này với tốc độ hết cỡ để suy ra số mũ đường cong. Vì vậy phải đo sau hai mục
   trên.

Mỗi kết quả hiện ra kèm nút **Use**. Kết quả chỉ được đề xuất, không tự áp
dụng, nên một lần đo sai không làm mất cài đặt đang có. Kết quả bị xoá khi đổi
game. Nên đo mỗi mục hai lần; nếu hai lần lệch nhau dưới 5% là được.

## Ổn định tâm khi bắn

GTA VI tạo lực cản ở cò R2 và rung tay cầm mỗi khi bắn. Gyro đọc cú rung đó
thành chuyển động ngắm, nên tâm ngắm rung theo đúng lúc bắn. Preset bật mục
"Steadier while firing" (R2 fires): trong lúc giữ R2 và thêm 0,35 giây sau khi
nhả, phần lọc run tay được nâng lên 15°/s và phần làm mượt lên 25°/s. Rung do
súng là chuyển động nhỏ và nhanh nên bị lọc mất. Kéo tay xuống để ghìm giật
súng là chuyển động lớn hơn nên vẫn đi qua. Lúc đang lọc, ô State trên portal
hiện "aiming, steadied".

Nếu thấy ghìm giật súng bị ì, giảm "Ignore below, firing" xuống 10. Nếu tâm
vẫn rung khi bắn, tăng "Smooth below, firing" lên 35 hoặc 40.

## Nếu chiều lái bị ngược

Chiều nghiêng tay cầm (roll) được suy ra từ quy ước trục của Sony, chưa thử
trên máy thật. Nếu nghiêng trái mà xe rẽ phải: chuyển sang chế độ Vehicle trên
portal, rồi chạm ô **Leaning × Left stick ⇆** để đổi giữa + và −. Làm tương tự
với chế độ Flying.

## Thêm: stick tạm dừng gyro

Mục "The physical stick" có thêm **Stick pauses the gyro**. Khi bật, lúc ngón
cái đang đặt trên một stick thì stick đó đi thẳng vào game và gyro tạm nghỉ.
Fortnite và Overwatch có tuỳ chọn tương tự. Mặc định tắt, nghĩa là gyro và stick
cộng vào nhau.

## Chờ game khởi động xong (`attach_wait`)

Trên firmware 7.40 với kstuff-ng, GTA VI chạy nhờ backport. Nếu gyroaim chạm
vào game trong vài giây đầu, game crash với SIGSEGV (page fault khi ghi lên
stack của `eboot.bin`). Sau đó game cứ crash mãi, kể cả khi đã tắt gyroaim,
cho đến khi khởi động lại máy. Nếu gắn vào lúc game đã nạp xong thì chạy bình
thường.

Vì vậy preset đặt `attach_wait=30`: sau khi mở GTA, gyroaim đợi 30 giây rồi mới
gắn vào. Gyro không chạy ở màn hình mở đầu, bù lại game không bị crash. Chỉnh
ở mục "Starting" > "Wait after launch" trên portal; thay đổi có hiệu lực từ lần
mở game sau. Nếu service được bật khi game đã chạy sẵn (ví dụ gửi qua elfldr)
thì gyroaim gắn vào ngay, không đợi.

Nếu đã lỡ crash một lần, hãy khởi động lại máy trước khi thử lại.

## Cảnh báo

- Công cụ này ghi vào bộ nhớ của game đang chạy, nên hãy **lưu game trước khi
  thử**.
- **Không dùng trong GTA Online.** Nó thay đổi input mà game nhận được, có thể
  vi phạm điều khoản, và nếu game crash giữa trận thì rất phiền.
- Bản gốc được kiểm chứng trên CFI-2015, firmware 13.20 với kstuff-lite 1.11.
  Firmware khác thì tuỳ vào SDK và kstuff có hỗ trợ hay không.

## Build

- `make -C tests check` chạy toàn bộ test trên máy host.
- `make -C app deploy PS5_HOST=<ip>` build và cài app. Lệnh này cần Linux, vì
  SDK `ps5-payload-dev` chỉ chạy trên Linux. Cách khác là để workflow
  `.github/workflows/build.yml` build trên GitHub Actions rồi tải artifact
  `PPSA99510.zip` về.
