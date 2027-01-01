#pragma once
#include <stdint.h>

#if defined(SPIDER_RU)
#define TITLE_FONT 4
#define MOVE_FORMAT "%s  •  %u ход%s"
static const char *move_suffix(uint32_t n) {
    if (n % 100 >= 11 && n % 100 <= 14)
        return "ов";
    if (n % 10 == 1)
        return "";
    return n % 10 >= 2 && n % 10 <= 4 ? "а" : "ов";
}
#define TXT_LEVEL_ONE "1 масть"
#define TXT_LEVEL_TWO "2 масти"
#define TXT_LEVEL_FOUR "4 масти"
#define TXT_SAVE_ERROR "Не удалось сохранить партию"
#define TXT_WIN "Победа!"
#define TXT_ALL_DONE "Все восемь рядов собраны"
#define TXT_TITLE "Паук"
#define TXT_NEW "Новая"
#define TXT_EXIT "Выход"
#define TXT_TAP_MARK "Коснитесь столбца с полоской"
#define TXT_TAP_CARD "Коснитесь карты, затем нужного столбца"
#define TXT_SKIP "Коснитесь поля, чтобы пропустить"
#define TXT_FINISHED "Партия завершена"
#define TXT_UNDO "Отменить"
#define TXT_REPLAY "Повторить"
#define TXT_HINT "Подсказка"
#define TXT_DEAL "Раздать (%d)"
#define TXT_NEW_GAME "Новая игра"
#define TXT_DIFFICULTY "Выберите сложность"
#define TXT_REPLACE "Текущая партия будет заменена"
#define TXT_CONTINUE "Продолжить партию"
#define TXT_BACK "Назад"
#define TXT_EMPTY_UNDO "Пока нечего отменять"
#define TXT_TAP_ARROW "Коснитесь столбца со стрелкой"
#define TXT_DEAL_NEXT "Раздайте следующий ряд"
#define TXT_NO_MOVES "Больше нет ходов"
#define TXT_FILL "Заполните пустые столбцы"
#define TXT_NO_STOCK "Колода закончилась"
#define TXT_NO_TARGET "Эту карту пока некуда перенести"
#define TXT_SAME_SUIT "Выберите ряд одной масти по порядку"
#elif defined(SPIDER_EN)
#define TITLE_FONT 3
#define MOVE_FORMAT "%s  •  %u move%s"
static const char *move_suffix(uint32_t n) {
    return n == 1 ? "" : "s";
}
#define TXT_LEVEL_ONE "1 suit"
#define TXT_LEVEL_TWO "2 suits"
#define TXT_LEVEL_FOUR "4 suits"
#define TXT_SAVE_ERROR "Could not save this game"
#define TXT_WIN "You win!"
#define TXT_ALL_DONE "All eight runs complete"
#define TXT_TITLE "Spider"
#define TXT_NEW "New"
#define TXT_EXIT "Exit"
#define TXT_TAP_MARK "Tap an underlined column"
#define TXT_TAP_CARD "Tap a card, then its destination"
#define TXT_SKIP "Tap the board to skip"
#define TXT_FINISHED "Game complete"
#define TXT_UNDO "Undo"
#define TXT_REPLAY "Replay"
#define TXT_HINT "Hint"
#define TXT_DEAL "Deal (%d)"
#define TXT_NEW_GAME "New game"
#define TXT_DIFFICULTY "Choose a difficulty"
#define TXT_REPLACE "This will replace your current game"
#define TXT_CONTINUE "Resume game"
#define TXT_BACK "Back"
#define TXT_EMPTY_UNDO "Nothing to undo"
#define TXT_TAP_ARROW "Tap the column with the arrow"
#define TXT_DEAL_NEXT "Deal the next row"
#define TXT_NO_MOVES "No moves left"
#define TXT_FILL "Fill all empty columns first"
#define TXT_NO_STOCK "No deals left"
#define TXT_NO_TARGET "No moves for this card"
#define TXT_SAME_SUIT "Select a descending run in one suit"
#else
#error Choose SPIDER_EN or SPIDER_RU
#endif
