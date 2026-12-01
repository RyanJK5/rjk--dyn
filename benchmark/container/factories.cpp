#include "factories.hpp"

#include <cstddef>
#include <utility>

namespace rjk_bench {

// 16 bytes fits every small buffer compared here; 64 bytes fits none of them.
template <Footprint F>
constexpr std::size_t DataSize = F == Footprint::Small ? 16 : 64;

template <int Kind, Footprint F>
struct Element {
    int data{};
    std::byte padding[DataSize<F> - sizeof(int)]{};

    auto getData() const -> int {
        return data * (Kind + 1) + Kind;
    }
};

template <int Kind, Footprint F>
struct VirtualElement final : ICounter {
    int data{};
    std::byte padding[DataSize<F> - sizeof(int)]{};

    explicit VirtualElement(int d) : data{d} { }

    auto getData() const -> int override {
        return data * (Kind + 1) + Kind;
    }
};

template <typename Make>
static auto Dispatch(int kind, Footprint footprint, Make make) {
    auto pick = [&]<Footprint F>() {
        switch (kind) {
        case 0: return make.template operator()<0, F>();
        case 1: return make.template operator()<1, F>();
        case 2: return make.template operator()<2, F>();
        default: return make.template operator()<3, F>();
        }
    };
    static_assert(KindCount == 4);
    return footprint == Footprint::Small
        ? pick.template operator()<Footprint::Small>()
        : pick.template operator()<Footprint::Large>();
}

auto MakeDuckCounter(int kind, Footprint footprint, int initial) -> DuckCounter {
    return Dispatch(kind, footprint, [&]<int K, Footprint F>() {
        return DuckCounter{std::in_place_type<Element<K, F>>, initial};
    });
}

auto MakeDirectDuckCounter(int kind, Footprint footprint, int initial) -> DirectDuckCounter {
    return Dispatch(kind, footprint, [&]<int K, Footprint F>() {
        return DirectDuckCounter{std::in_place_type<Element<K, F>>, initial};
    });
}

auto MakeVirtualCounter(int kind, Footprint footprint, int initial) -> std::unique_ptr<ICounter> {
    return Dispatch(kind, footprint, [&]<int K, Footprint F>() -> std::unique_ptr<ICounter> {
        return std::make_unique<VirtualElement<K, F>>(initial);
    });
}

auto MakeAnyAnyCounter(int kind, Footprint footprint, int initial) -> AnyAnyCounter {
    return Dispatch(kind, footprint, [&]<int K, Footprint F>() {
        return AnyAnyCounter{std::in_place_type<Element<K, F>>, initial};
    });
}

auto MakeProxyCounter(int kind, Footprint footprint, int initial) -> ProxyCounter {
    return Dispatch(kind, footprint, [&]<int K, Footprint F>() {
        return pro::make_proxy<CounterFacade, Element<K, F>>(initial);
    });
}

}
