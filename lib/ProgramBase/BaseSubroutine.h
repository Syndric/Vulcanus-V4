#ifndef BASESUBROUTINE_H
#define BASESUBROUTINE_H

#include "BaseClass.h"

namespace Classes {

/**
 * @class BaseSubroutine
 * @brief Abstract base class for a single strategic routine.
 *
 * Inherits from BaseClass and provides a life-cycle interface
 * (start, execute, stop, etc.) to be managed by a SubroutineManager.
 */
class BaseSubroutine : public BaseClass {
 public:
  /// @brief Default deconstructor
  virtual ~BaseSubroutine() = default;

  /// @brief Constructor with id
  BaseSubroutine(const BaseSetup& setup) : BaseClass(setup) {}

  // --- Life-Cycle Methods for the SubroutineManager ---

  /**
   * @brief Called once when the subroutine begins execution.
   * Use this for one-time setup before execute() is called.
   */
  virtual void start() = 0;

  /**
   * @brief Called repeatedly (e.g., every loop) while the subroutine is active.
   * This is where the main logic of the routine goes.
   */
  virtual void execute() = 0;

  /**
   * @brief Called to gracefully stop the subroutine.
   * Use this for any necessary cleanup (e.g., stop motors).
   */
  virtual void stop() = 0;

  /**
   * @brief Called to reset the subroutine to its initial state
   * so it can be run again.
   */
  virtual void reset() = 0;

  /**
   * @brief Checked by the manager to see if this routine is finished.
   * @return true if the routine has completed its task, false otherwise.
   */
  virtual bool isFinished() = 0;

  /**
   * @brief Checked by the manager to see if this routine needs to be interrupted.
   * @return true if the routine has completed its task, false otherwise.
   */
  virtual bool isInterrupt() = 0;

  // --- We still need to implement the pure virtual functions from BaseClass ---

  /**
   * @brief Initialize the subroutine (e.g., check sensors, hardware).
   * This is inherited from BaseClass.
   */
  virtual bool init() = 0;

  /**
   * @brief Get info about the subroutine.
   * This is inherited from BaseClass.
   */
  virtual const char* getInfo() = 0;
};
}  // namespace Classes

#endif  // BASESUBROUTINE_H