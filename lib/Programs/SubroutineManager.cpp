
#include "SubroutineManager.h"

namespace Classes {

SubroutineManager::SubroutineManager(const BaseSetup& setup)
    : BaseClass(setup),
      m_currentIndex(0),
      m_needsStart(true) {}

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
    // keep flags vector aligned
    m_startedFlags.push_back(false);
  }
}

void SubroutineManager::reset() {
  if (!m_routines.empty() && !m_needsStart) {
    m_routines[m_currentIndex]->stop();
  }
  m_currentIndex = 0;
  m_needsStart = true;
  m_inInterrupt = false;
  m_returnIndex = 0;
  for (auto f : m_startedFlags)
    f = false;
}

size_t SubroutineManager::findIndex(BaseSubroutine* routine) const {
  for (size_t i = 0; i < m_routines.size(); ++i) {
    if (m_routines[i] == routine) return i;
  }
  return (size_t)-1;
}

void SubroutineManager::ensureStartedFlags() {
  if (m_startedFlags.size() != m_routines.size()) {
    m_startedFlags.assign(m_routines.size(), false);
  }
}

void SubroutineManager::run() {
  if (!initSuccess_ || m_routines.empty()) return;
  if (m_concurrent) {
    runConcurrent();
  } else {
    runSequential();
  }
}

void SubroutineManager::runSequential() {
  // --- "Interrupt" preemption: check first ---
  if (!m_inInterrupt && m_lineProgram && m_lineDetectCb && m_lineDetectCb()) {
    size_t idx = findIndex(m_lineProgram);
    if (idx == (size_t)-1) {
      // if not present, push to front to ensure it exists
      add(m_lineProgram);
      idx = m_routines.size() - 1;
    }
    m_returnIndex = m_currentIndex;
    m_currentIndex = idx;
    m_needsStart = true;
    m_inInterrupt = true;
  }

  BaseSubroutine* current = m_routines[m_currentIndex];
  if (!current) return;

  // 1) if finished, transition
  if (current->isFinished()) {
    current->stop();
    current->reset();

    if (m_inInterrupt && current == m_lineProgram) {
      // return to where we were
      m_currentIndex = (m_returnIndex < m_routines.size()) ? m_returnIndex : 0;
      m_inInterrupt = false;
    } else {
      // advance normally
      m_currentIndex = (m_currentIndex + 1) % m_routines.size();
    }
    m_needsStart = true;
    current = m_routines[m_currentIndex];
    if (!current) return;
  }

  // 2) start if needed
  if (m_needsStart) {
    current->start();
    m_needsStart = false;
  }

  // 3) run
  current->execute();
}

void SubroutineManager::runConcurrent() {
  // --- give priority to line interrupt ---
  if (m_lineProgram && m_lineDetectCb && m_lineDetectCb()) {
    // Run *only* the line program until it finishes
    size_t idx = findIndex(m_lineProgram);
    if (idx == (size_t)-1) {
      add(m_lineProgram);
      idx = m_routines.size() - 1;
    }
    BaseSubroutine* line = m_routines[idx];
    if (!m_startedFlags[idx]) {
      line->start();
      m_startedFlags[idx] = true;
    }
    if (!line->isFinished()) {
      line->execute();
      return;
    } else {
      line->stop();
      line->reset();
      m_startedFlags[idx] = false;
      return;
    }
  }

  // --- otherwise, execute everyone cooperatively ---
  ensureStartedFlags();
  for (size_t i = 0; i < m_routines.size(); ++i) {
    BaseSubroutine* r = m_routines[i];
    if (!r) continue;
    // (optional) don't run the line program unless the interrupt fires
    if (r == m_lineProgram) continue;

    if (!m_startedFlags[i]) {
      r->start();
      m_startedFlags[i] = true;
    }
    if (!r->isFinished()) {
      r->execute();
    } else {
      r->stop();
      r->reset();
      m_startedFlags[i] = false;
    }
  }
}

} // namespace Classes
