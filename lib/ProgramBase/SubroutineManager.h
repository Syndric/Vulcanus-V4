#ifndef SUBROUTINEMANAGER_H
#define SUBROUTINEMANAGER_H

#include <functional>
#include <vector>

#include "BaseClass.h"
#include "BaseSubroutine.h"

namespace Classes {

/**
 * @class SubroutineManager
 * @brief Manages a list of subroutines sequentially.
 *
 * Features:
 * - Sequential mode: run one routine until it finishes, then advance.
 * - "Line interrupt" preemption: if a callback reports the white line, the
 *  manager jumps to a designated line program, then returns to the previous
 *  routine when the line program finishes.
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

  /// Set the global line/turnaround routine that should run on interrupt
  void setLineProgram(BaseSubroutine* routine) { m_lineProgram = routine; }

  /// Main update method
  void run();

  /// Reset manager state to the beginning
  void reset();

 private:
  // routines
  std::vector<BaseSubroutine*> m_routines;
  size_t m_currentIndex;
  bool m_needsStart;

  // interrupt / preemption
  BaseSubroutine* m_lineProgram{nullptr};
  bool m_inInterrupt{false};
  size_t m_returnIndex{0};

  // helpers
  size_t findIndex(BaseSubroutine* routine) const;
  void runSequential();
};

}  // namespace Classes

#endif  // SUBROUTINEMANAGER_H