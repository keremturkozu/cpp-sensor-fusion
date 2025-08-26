#pragma once

#include <atomic>
#include <functional>
#include <thread>

namespace sf {

template <typename SampleT>
class ISensor {
public:
    using Callback = std::function<void(const SampleT &)>;

    virtual ~ISensor() = default;
    virtual void start(Callback on_sample) = 0;
    virtual void stop() = 0;
};

} // namespace sf



