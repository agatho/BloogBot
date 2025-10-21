#pragma once

#include <memory>
#include <stack>
#include <string_view>

namespace WoW::AI {

// Forward declaration
class StateMachine;

// Abstract base class for all bot states
class BotState {
public:
    virtual ~BotState() = default;

    // Called when state is pushed onto the stack
    virtual void OnEnter() {}

    // Called every frame while state is active
    virtual void Update() = 0;

    // Called when state is popped from the stack
    virtual void OnExit() {}

    // Get state name for debugging
    [[nodiscard]] virtual std::string_view GetName() const = 0;

    // Check if state should transition to another state
    [[nodiscard]] virtual bool ShouldExit() const { return false; }

protected:
    // Helper to push a new state
    void PushState(std::unique_ptr<BotState> newState);

    // Helper to pop current state
    void PopState();

    // Reference to the state machine (set by StateMachine)
    StateMachine* m_stateMachine{nullptr};

    friend class StateMachine;
};

// State machine using stack-based FSM (like BloogBot)
class StateMachine {
public:
    StateMachine() = default;

    void PushState(std::unique_ptr<BotState> state) {
        if (!m_states.empty()) {
            m_states.top()->OnExit();
        }

        state->m_stateMachine = this;
        state->OnEnter();
        m_states.push(std::move(state));
    }

    void PopState() {
        if (m_states.empty()) return;

        m_states.top()->OnExit();
        m_states.pop();

        if (!m_states.empty()) {
            m_states.top()->OnEnter();
        }
    }

    void Update() {
        if (m_states.empty()) return;

        auto& currentState = m_states.top();
        currentState->Update();

        if (currentState->ShouldExit()) {
            PopState();
        }
    }

    [[nodiscard]] bool HasStates() const {
        return !m_states.empty();
    }

    [[nodiscard]] std::string_view GetCurrentStateName() const {
        if (m_states.empty()) return "None";
        return m_states.top()->GetName();
    }

    void Clear() {
        while (!m_states.empty()) {
            m_states.pop();
        }
    }

private:
    std::stack<std::unique_ptr<BotState>> m_states;
};

// Helper implementations for BotState
inline void BotState::PushState(std::unique_ptr<BotState> newState) {
    if (m_stateMachine) {
        m_stateMachine->PushState(std::move(newState));
    }
}

inline void BotState::PopState() {
    if (m_stateMachine) {
        m_stateMachine->PopState();
    }
}

} // namespace WoW::AI
