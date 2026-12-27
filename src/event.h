#ifndef EVENT_H
#define EVENT_H

#define BUFFER_MAX 40

typedef struct
{
    int h;
    int m;
    int node;
    int queries;
    int latency;
} Event;

/// @brief Читает сообщение.
///
/// Извлекает из сообщения поля.
/// @param p_event Указатель на событие для записи полей.
/// @return Код состояния.
/// @retval 0 Успех.
/// @retval 1 Некорректное значение поля минут.
int read_event(Event *p_event);

/// @brief Извлекает полное время в минутах.
/// @param p_event Указатель на событие.
/// @return Количество минут.
int get_mins(const Event *p_event);

/// @brief Проверяет регламент и заполненность буфера.
/// @param events Массив событий.
/// @param count Количество событий в массиве.
/// @return Результат проверки регламента и заполненности буфера.
/// @retval 1 Условия соблюдены, требуется обработка буфера.
/// @retval 0 Условия не соблюдены.
int is_should_archive(Event *events, int count);

/// @brief Удаляет дубликаты событий.
/// @param events Массив событий.
/// @param count Количество событий в массиве.
/// @return Количество событий в массиве без дубликатов.
int filter_duplicates(Event *events, int count);

/// @brief Проверяет, является ли элемент дубликатом.
/// @param p_event Указатель на событие.
/// @param events Массив событий.
/// @param count Количество событий в массиве.
/// @return Результат проверки на дубликат.
/// @retval 1 Элемент является дубликатом.
/// @retval 0 Элемент не является дубликатом.
int is_duplicate(const Event *p_event, const Event *events, int count);

/// @brief Поиск наиболее близкого значения node к заданному значению.
/// @param node Искомый узел сервера.
/// @param events Массив событий.
/// @param count Количество событий в массиве.
/// @return Индекс элемента, удовлетворяющего условиям.
int find_event(int node, const Event *events, int count);

/// @brief Сортирует события.
///
/// Использует сортировку вставками.
/// Порядок сортировки: по времени по возрастанию.
/// @param events Массив событий.
/// @param count Количество событий в массиве.
void sort_events(Event *events, int count);

/// @brief Записывает содержимое буфера в файл.
/// @param events Массив событий.
/// @param count Количество событий в массиве.
/// @return Код состояния.
/// @retval 0 Успех.
/// @retval 1 Не удалось открыть файл.
int write_archive(const Event *events, int count);

#endif // EVENT_H