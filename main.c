#include <nds.h>
#include <stdio.h>

int main(void) {
    // Инициализация видео (как на реальной DS)
    videoSetMode(MODE_0_3D); 
    vramSetBankA(VRAM_A_MAIN_BG);
    
    // Консоль на верхнем экране для вывода текста
    consoleInit(0, 0, BgType_Text4bpp, BgSize_T_256x256, 0, 2, true, true);
    
    // Инициализация сенсорного экрана (нижний экран)
    touchPosition touch;
    
    int score = 0;
    char scoreText[32];

    while (1) {
        // Обновляем системные прерывания (нужно для работы тачскрина и кнопок)
        scanKeys();
        touchRead(&touch);

        // Очистка консоли (верхний экран)
        consoleClear();

        // Вывод счета
        sprintf(scoreText, "Score: %d\n\n", score);
        iprintf(scoreText);
        iprintf("Touch the bottom screen\nto score a point!\n");

        // Логика клика (нажатие стилусом по нижнему экрану)
        if (keysDown() & KEY_TOUCH) {
            // Проверяем, что нажали в центр экрана (примерно)
            if (touch.px > 64 && touch.px < 192 && touch.py > 64 && touch.py < 128) {
                score++;
                // Звук или визуальный фидбек (пока просто добавим очко)
            }
        }

        // Ждем следующий кадр (60 fps)
        swiWaitForVBlank();
    }
    return 0;
}
