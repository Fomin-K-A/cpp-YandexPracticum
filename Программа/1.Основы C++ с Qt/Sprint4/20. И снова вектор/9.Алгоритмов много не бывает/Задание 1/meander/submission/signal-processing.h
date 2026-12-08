#pragma once
#include <cstdint>
#include <vector>
#include <numbers>
#include <cassert>

enum class SignalType {
    kSin,
    kCos,
    kMeander
};

struct SignalData {
    SignalType signal_type; // Тип сигнала.
    int samples;            // Длина сигнала.
    int wave_length;        // Длина волны.
    int16_t amplitude;      // Максимальное значение.
    double cycle;           // Скважность меандра.
};

inline void ReplicateSignal(std::vector<int16_t>& signal, size_t desired_length) {
    assert(signal.size() > 0);
    size_t wave_length = signal.size();
    while (signal.size() < desired_length) {
        size_t max_insert = desired_length - signal.size();
        size_t to_insert = std::min(wave_length, max_insert);

        std::copy_n(signal.begin(), to_insert, std::back_inserter(signal));
    }
}

inline std::vector<int16_t> GenerateSignal(SignalData data) {
    if (data.samples <= 0 || data.wave_length <= 0) {
        return {};
    }

    // Строим один период. Если весь сигнал короче, строим только его начало.
    const int length = data.wave_length;
    std::vector<int16_t> signal(length, -data.amplitude);

    if (data.signal_type == SignalType::kMeander) {
        // Сколько клеток полного периода должны иметь верхний уровень?
        const int positive_count =
            static_cast<int>(data.cycle * data.wave_length);

        // Нижний уровень уже записан. Меняем первые клетки на верхний.
        std::fill_n(signal.begin(), std::min(positive_count, length),
                    data.amplitude);
    } else {
        for (int i = 0; i < length; ++i) {
            const double angle = i * 2.0 * std::numbers::pi / data.wave_length;

            if (data.signal_type == SignalType::kSin) {
                signal[i] = static_cast<int16_t>(data.amplitude * std::sin(angle));
            } else {
                signal[i] = static_cast<int16_t>(data.amplitude * std::cos(angle));
            }
        }
    }

    // Заранее выделяем место, чтобы при копировании вектор
    // не переместил в памяти элементы, из которых идёт чтение.
    signal.reserve(data.samples);
    ReplicateSignal(signal, data.samples);
    return signal;
}

inline void ApplyDecayAndAttack(std::vector<int16_t>& signal,
                                size_t max_length) {
    // Если сигнал короче max_length, берём только доступные отсчёты.
    const size_t length = std::min(signal.size(), max_length);
    if (length == 0) {
        return;
    }

    // 1. Затухание. Обходим последние length элементов слева направо.
    // При length = 4 числитель принимает значения 4, 3, 2, 1.
    auto decay_begin = signal.end() - length;
    size_t i = length;

    std::transform(decay_begin, signal.end(), decay_begin,
                   [&i, length](int16_t sample) {
                       const double factor = static_cast<double>(i) / length;
                       --i;
                       return static_cast<int16_t>(sample * factor);
                   });

    // 2. Атака. Обходим первые length элементов слева направо.
    // При length = 4 числитель принимает значения 0, 1, 2, 3.
    i = 0;

    std::transform(signal.begin(), signal.begin() + length, signal.begin(),
                   [&i, length](int16_t sample) {
                       const double factor = static_cast<double>(i) / length;
                       ++i;
                       return static_cast<int16_t>(sample * factor);
                   });
}
