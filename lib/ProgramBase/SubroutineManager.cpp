#include "SubroutineManager.h"

#include <algorithm>  // For std::fill (though no longer used, good to keep for <vector>)

namespace Classes {

SubroutineManager::SubroutineManager(const BaseSetup& setup)
    : BaseClass(setup),
      m_currentIndex(0),
      m_needsStart(true),
      m_lineProgram(nullptr),
      m_inInterrupt(false),
      m_returnIndex(0) {}

bool SubroutineManager::init() {
  for (BaseSubroutine* r : m_routines) {
    if (r == nullptr || !r->init()) {
      initSuccess_ = false;
      return false;
    }
  }
  initSuccess_ = true;
  return true;
}

const char* SubroutineManager::getInfo() {
  if (!m_routines.empty() && m_currentIndex < m_routines.size()) {
    if (m_routines[m_currentIndex] != nullptr) {
      return m_routines[m_currentIndex]->getInfo();
    }
  }
  return setup_.getId();
}

void SubroutineManager::add(BaseSubroutine* routine) {
  if (routine) {
    m_routines.push_back(routine);
  }
}

void SubroutineManager::reset() {
  // Stop the current routine if it's running
  if (!m_routines.empty() && !m_needsStart &&
      m_currentIndex < m_routines.size()) {
    if (m_routines[m_currentIndex]) {
      m_routines[m_currentIndex]->stop();
    }
  }

  // Reset all state variables
  m_currentIndex = 0;
  m_needsStart = true;
  m_inInterrupt = false;
  m_returnIndex = 0;
}

size_t SubroutineManager::findIndex(BaseSubroutine* routine) const {
  if (routine == nullptr) return (size_t)-1;

  for (size_t i = 0; i < m_routines.size(); ++i) {
    if (m_routines[i] == routine) return i;
  }
  return (size_t)-1;
}

void SubroutineManager::run() {
  if (!initSuccess_ || m_routines.empty()) return;

  runSequential();
}

void SubroutineManager::runSequential() {
  // Ensure we have a valid index
  if (m_currentIndex >= m_routines.size()) {
    m_currentIndex = 0;
  }

  BaseSubroutine* current = m_routines[m_currentIndex];
  if (!current) return;

  // --- 1) Check for a *new* interrupt ---
  // We can only be interrupted if:
  // A) We are not *already* in an interrupt.
  // B) A line program is set (m_lineProgram != nullptr).
  // C) The *current* routine is signaling an interrupt.
  // D) The current routine is NOT the line program itself.
  if (!m_inInterrupt && m_lineProgram != nullptr && current != m_lineProgram &&
      current->isInterrupt()) {
    // Find the index of the line program
    size_t lineIndex = findIndex(m_lineProgram);

    // Ensure the line program is valid and *in the list*
    if (lineIndex != (size_t)-1) {
      // Stop the routine that was just interrupted
      current->stop();

      // Save our current index so we can return to it
      m_returnIndex = m_currentIndex;

      // Set the new state
      m_inInterrupt = true;
      m_currentIndex = lineIndex;
      m_needsStart = true;  // The line program needs to be started

      // Update the local 'current' pointer to the line program
      current = m_routines[m_currentIndex];
      if (!current) return;  // Safety check
    }
  }

  // --- 2) Check if the *current* routine is finished ---
  if (current->isFinished()) {
    current->stop();
    current->reset();

    if (m_inInterrupt && current == m_lineProgram) {
      // We just finished the interrupt. Return to where we were.
      m_currentIndex = (m_returnIndex < m_routines.size()) ? m_returnIndex : 0;
      m_inInterrupt = false;
    } else if (!m_inInterrupt) {
      // We finished a normal routine. Advance normally,
      // BUT skip the line program if we land on it.

      size_t nextIndex = m_currentIndex;
      do {
        // Advance to the next index
        nextIndex = (nextIndex + 1) % m_routines.size();

        // Keep looping as long as the *next* routine is our special
        // line program AND we haven't looped all the way back to
        // where we started (which would be an endless loop).
      } while (m_routines[nextIndex] == m_lineProgram &&
               nextIndex != m_currentIndex);

      // Set the new index
      m_currentIndex = nextIndex;
    }

    m_needsStart = true;  // The *new* routine needs to be started

    // Update local pointer to the *new* current routine
    current = m_routines[m_currentIndex];
    if (!current) return;
  }

  // --- 3) Start if needed ---
  if (m_needsStart) {
    current->start();
    m_needsStart = false;
  }

  // --- 4) Run ---
  current->execute();
}

}  // namespace Classes