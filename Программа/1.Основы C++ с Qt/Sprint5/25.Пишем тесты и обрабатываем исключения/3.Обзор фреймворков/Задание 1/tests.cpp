#include "practicum_tests.h"
#include "tv.h"

PRAC_TEST(TvStatus) { 
    TV tv; 
    PracCheck(!tv.IsTurnedOn(), "Проверка: телевизор выключен после инициализации"); 
    tv.TurnOn(); 
    PracCheck(tv.IsTurnedOn(), "Проверка: телевизор включён после включения"); 
    tv.TurnOff(); 
    PracCheck(!tv.IsTurnedOn(), "Проверка: телевизор выключен после выключения"); 
}

PRAC_TEST(InitialState) {
    TV tv;

    PracCheck(tv.IsTurnedOn() == false, "Проверка: телевизор при инициализации выключен");
    PracCheck(tv.GetCurrent() == 1, "Проверка: начальный канал равен 1");
    PracCheck(tv.GetMaxChan() == 100, "Проверка: максимальный доступный канал равен 100");
    PracCheck(tv.GetMinChan() == 1, "Проверка: минимальный доступный канал равен 1");
}

PRAC_TEST(SetValidChannel) {
    TV tv;
    tv.TurnOn();

    tv.SetChannel(100);
    PracCheck(tv.GetCurrent() == 100, "Проверка: переключение на максимальный канал");

    tv.SetChannel(1);
    PracCheck(tv.GetCurrent() == 1, "Проверка: переключение на минимальный канал");

    tv.SetChannel(49);
    PracCheck(tv.GetCurrent() == 49, "Проверка: переключение на канал внутри допустимого диапазона");
}

PRAC_TEST(SetInvalidChannel) {
    TV tv;
    tv.TurnOff();

    const int current_channel = tv.GetCurrent();

    tv.SetChannel(40);
    PracCheck(tv.GetCurrent() == current_channel,
        "Проверка: канал не меняется при выключенном телевизоре");

    tv.TurnOn();

    tv.SetChannel(tv.GetMaxChan() + 1);
    PracCheck(tv.GetCurrent() == current_channel,
        "Проверка: канал не меняется при превышении максимального номера");

    tv.SetChannel(tv.GetMinChan() - 1);
    PracCheck(tv.GetCurrent() == current_channel,
        "Проверка: канал не меняется при номере меньше минимального");
}