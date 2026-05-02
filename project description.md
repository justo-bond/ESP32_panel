Есть панель ESP32-S3
Необходимо для нее разработать прошивку для нее на LVGL
которая будет отправлять данные в MQTT
Прошивка должна уметь подключаться к WIFI

Smart Home Panel UI — Project Specification

1. Общая концепция

Интерфейс предназначен для:

* ESP32 панели (LVGL)


Архитектура:

* единый state (MQTT / backend)
* разные UI клиенты
* UI = отображение + отправка событий

⸻

2. Навигация

Экраны (горизонтальный swipe)

0 — Гостиная
1 — СПА
2 — Санузел
3 — Общее

Переключение:

* swipe влево/вправо
* тап по иконке наверху экрана

👉 Нет сводного экрана

⸻

3. Структура экранов

Гостиная

* Верхний свет → toggle-only
* Подсветка потолка → brightness (popup)
* Подсветка стены → RGB (popup)
* Теплый пол → температура (popup)

⸻

СПА

* Джакузи → toggle-only
* Хамам → toggle-only
* Подсветка → RGB (popup)

⸻

Санузел

* Свет → toggle-only
* Теплый пол → температура (popup)

⸻

Общее

* Уличный свет → brightness (popup)
* Бризер → toggle-only
* Вентиляция → readonly (иконки)

⸻

4. Типы карточек

4.1 Toggle-only

* только включение/выключение
* нет popup

Поведение:

* тап по карточке = toggle
* тап по switch = toggle

⸻

4.2 Control-card (с popup)

Содержит параметры:

* brightness
* color
* temperature

Поведение:

* тап по карточке = открыть popup
* тап по switch = toggle

⸻

5. Popup система

5.1 Общие правила

* один popup на всё приложение
* popup fullscreen overlay
* закрытие:
    * кнопка ✕
    * тап вне зоны

👉 Закрытие = применение изменений

⸻

5.2 Типы popup

RGB popup

Color picker (slider)
Brightness slider
ON/OFF

⸻

White popup

Brightness slider
ON/OFF

⸻

Temperature popup

Current temperature (readonly)
Setpoint ( + / - )
ON/OFF

⸻

6. Модель состояния

6.1 Основное состояние (device)

typedef struct {
    bool power;
    int brightness;
    uint32_t color;
    int current;
    int setpoint;
} device_t;

⸻

6.2 Временное состояние (popup draft)

typedef struct {
    bool power;
    int brightness;
    uint32_t color;
    int setpoint;
} popup_state_t;

⸻

7. Жизненный цикл popup

7.1 Открытие

device → draft

⸻

7.2 Изменение

* все изменения идут в draft
* MQTT не отправляется

⸻

7.3 Закрытие

draft → device → MQTT

⸻

8. События

Карточка

Действие	Результат
tap (control-card)	открыть popup
tap (toggle-only)	toggle
tap switch	toggle

⸻

Popup

Действие	Результат
изменение slider	обновление draft
изменение цвета	обновление draft
+/- температура	обновление draft
закрытие	APPLY

⸻

9. LVGL архитектура

9.1 Навигация

Использовать:

lv_tileview (горизонтальный)

⸻

9.2 Карточка

card
 ├── content_area (clickable)
 └── switch

⸻

9.3 Popup

popup_root (fullscreen, hidden)
 └── popup_content (dynamic)

⸻

10. Event handling (LVGL)

Control-card

lv_obj_add_event_cb(card, open_popup_cb, LV_EVENT_CLICKED, data);
lv_obj_add_event_cb(sw, toggle_cb, LV_EVENT_VALUE_CHANGED, data);

⸻

Stop propagation

lv_event_stop_bubbling(e);

⸻

11. MQTT модель (пример)

living/ceiling/power
living/ceiling/brightness
living/wall/color
living/floor/current
living/floor/setpoint

⸻

12. UX принципы

* нет inline управления
* всё сложное — через popup
* минимализм
* единообразие поведения
* отсутствие перегрузки
* быстрый доступ к toggle

⸻

13. Ограничения (осознанные)

* нет realtime отправки значений
* нет отдельной кнопки “применить”
* нет отмены (пока)
* один popup на всё

⸻

14. Приоритет реализации

1. Экран “Гостиная”
2. Типы карточек
3. Popup (Temperature)
4. Popup (RGB)
5. Popup (White)
6. MQTT интеграция
7. Остальные экраны

⸻

15. Итог

Система построена как:

* state-driven UI
* единый UX для всех устройств
* минимальная нагрузка на ESP32
* масштабируемая архитектура

👉 UI = отображение состояния + отправка событий
👉 Логика = вне устройства

⸻