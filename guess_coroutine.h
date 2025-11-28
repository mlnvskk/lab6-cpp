#pragma once

#include <coroutine>

using namespace std;

struct GuessCoroutine {
    struct promise_type;
    using handle_type = coroutine_handle<promise_type>;

    struct promise_type {
        int last_answer = 0;

        GuessCoroutine get_return_object();
        suspend_always initial_suspend() noexcept;
        suspend_always final_suspend() noexcept;
        void unhandled_exception();
        void return_void() noexcept;
        suspend_always yield_value(int answer) noexcept;
    };

    handle_type h;

    explicit GuessCoroutine(handle_type handle);
    GuessCoroutine(const GuessCoroutine&) = delete;
    GuessCoroutine(GuessCoroutine&& other) noexcept;
    ~GuessCoroutine();

    void start();
    int send(int guess);
    bool is_finished() const;
};

GuessCoroutine guess_game();
