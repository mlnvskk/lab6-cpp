#include "guess_coroutine.h"
#include "global_data.h"

#include <random>
#include <iostream>

using namespace std;

int g_current_guess = 0;

GuessCoroutine GuessCoroutine::promise_type::get_return_object() {
    return GuessCoroutine{handle_type::from_promise(*this)};
}

suspend_always GuessCoroutine::promise_type::initial_suspend() noexcept {
    return {};
}

suspend_always GuessCoroutine::promise_type::final_suspend() noexcept {
    return {};
}

void GuessCoroutine::promise_type::unhandled_exception() {
    terminate();
}

void GuessCoroutine::promise_type::return_void() noexcept {
}

suspend_always GuessCoroutine::promise_type::yield_value(int answer) noexcept {
    last_answer = answer;
    return {};
}

GuessCoroutine::GuessCoroutine(handle_type handle) : h(handle) {}

GuessCoroutine::GuessCoroutine(GuessCoroutine&& other) noexcept : h(other.h) {
    other.h = nullptr;
}

GuessCoroutine::~GuessCoroutine() {
    if (h) {
        h.destroy();
    }
}

void GuessCoroutine::start() {
    if (h && !h.done()) {
        h.resume();
    }
}

int GuessCoroutine::send(int guess) {
    g_current_guess = guess;
    if (h && !h.done()) {
        h.resume();
        return h.promise().last_answer;
    }
    return 0;
}

GuessCoroutine guess_game() {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dist(1, 100);
    int secret = dist(gen);

    while (true) {
        if (g_current_guess < secret) {
            co_yield -1;
        } else if (g_current_guess > secret) {
            co_yield 1;
        } else {
            co_yield 0;
            co_return;
        }
    }
}
