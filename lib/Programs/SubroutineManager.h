
#ifndef SUBROUTINEMANAGER_H
#define SUBROUTINEMANAGER_H

#include <vector>
#include <functional>
#include "BaseClass.h"
#include "BaseSubroutine.h"

namespace Classes {

/**
 * @class SubroutineManager
 * @brief Manages a list of subroutines, either sequentially or cooperatively.
 *
 * Features:
 *  - Sequential mode (default): run one routine until it finishes, then advance.
 *  - Concurrent mode: call start() once and then execute() on all routines
 *    every loop (simple cooperative multitasking).
 *  - "Line interrupt" preemption: if a callback reports the white line, the
 *    manager jumps to a designated line program, then returns to the previous
 *    routine when the line program finishes.
 */
class SubroutineManager : public BaseClass {
 public:
  SubroutineManager(const BaseSetup& setup);
  virtual ~SubroutineManager() = default;

  // --- Implemented BaseClass Methods ---
  virtual bool init() override;
  virtual const char* getInfo() override;

  // --- Configuration ---
  void add(BaseSubroutine* routine);

  /// Enable/disable cooperative "run them all" mode
  void setConcurrent(bool enabled) { m_concurrent = enabled; }

  /// Set the global line/turnaround routine that should run on interrupt
  void setLineProgram(BaseSubroutine* routine) { m_lineProgram = routine; }

  /// Provide a callback that returns true when the ring line is detected
  void setLineDetectCallback(std::function<bool(void)> cb) { m_lineDetectCb = cb; }

  /// Main update method (handles sequential OR concurrent operation)
  void run();

  /// Reset manager state to the beginning
  void reset();

 private:
  // routines
  std::vector<BaseSubroutine*> m_routines;
  size_t m_currentIndex;
  bool m_needsStart;

  // concurrent mode bookkeeping
  bool m_concurrent{false};
  std::vector<bool> m_startedFlags; // parallel to m_routines

  // interrupt / preemption
  BaseSubroutine* m_lineProgram{nullptr};
  std::function<bool(void)> m_lineDetectCb;
  bool m_inInterrupt{false};
  size_t m_returnIndex{0};

  // helpers
  size_t findIndex(BaseSubroutine* routine) const;
  void ensureStartedFlags();
  void runSequential();
  void runConcurrent();
};

}  // namespace Classes

#endif  // SUBROUTINEMANAGER_H
