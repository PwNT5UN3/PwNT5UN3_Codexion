*This project has been created as part of the 42 curriculum by mawelsch*

---
## Description

Codexion is a multithreaded C project that explores concurrency concepts through a variation of the dining philosophers problem.

In this simulation, **N coders** sit around a shared quantum compiler. Between every adjacent pair of coders lies a dongle. To perform a compile operation, a coder must acquire both the left and right dongles. Once compilation finishes, the coder releases the dongles and proceeds to debug and refactor.

Each coder must compile at least **X times**, as specified by the user.

All relevant timing parameters are configurable:

* Time to burn out
* Time to compile
* Time to debug
* Time to refactor
* Dongle cooldown duration

If a coder exceeds the allowed burnout time—measured from the start of the simulation or from their last successful compile—they burn out. When this occurs, the entire simulation terminates.

The scheduler type is also chosen by the user. Two scheduling strategies are supported:

* **FIFO (First-In, First-Out)** – Priority is given to the coder whose request arrives first.
* **EDF (Earliest Deadline First)** – Priority is granted to the coder closest to burning out.

Before attempting to acquire dongles, a coder must consult the scheduler to determine whether they currently have priority.

---

## Instructions

### Compilation

Use the provided Makefile:

```bash
make
```

### Execution

Run the program using:

```bash
./codexion N1 N2 N3 N4 N5 N6 N7 fifo/edf
```

Where:

* **N1** – Number of coders
* **N2** – Time to burn out
* **N3** – Time to compile
* **N4** – Time to debug
* **N5** – Time to refactor
* **N6** – Minimum number of required compiles
* **N7** – Dongle cooldown time
* **fifo/edf** – Selected scheduler type

---

## Resources

### Classical Resources

* die.net (https://www.die.net/)                                        – General programming manuals
* GeeksforGeeks (https://www.geeksforgeeks.org/c/multithreading-in-c/)  – Multithreading in C with practical examples
* Wikipedia (https://en.wikipedia.org/wiki/Dining_philosophers_problem) – Overview of the dining philosophers problem

### AI Usage

AI tools were used for:

* Brainstorming overall architecture and synchronization structure
* Debugging logical issues (timing problems, race conditions, off-by-one errors)
* Assisting in writing the project documentation (README)

---

## Blocking Cases Handled

### Deadlock Prevention

A potential deadlock arises if a coder acquires one dongle but cannot obtain the second, resulting in prolonged resource blocking.

To prevent this, coders consult the scheduler before attempting to acquire any dongle. If both dongles cannot be granted together, the coder refrains from acquiring either one. This ensures that no single dongle remains unnecessarily locked.

Starvation is mitigated by the same mechanism. Since dongles are only acquired when both are available and priority is centrally managed, the likelihood of indefinite waiting is minimized.

### Cooldown Handling

After a dongle is released, it enters a cooldown phase during which it cannot be reacquired.

If a coder burns out:

1. The coder sets a shared flag containing their ID.
2. The monitor thread detects this condition.
3. A secondary termination flag is set.
4. A burnout event is logged.
5. All remaining coder threads exit.

### Log Serialization

To maintain ordered and consistent logging:

1. The printer mutex is locked.
2. The current timestamp is computed.
3. The log message is printed.
4. The mutex is released.

Computing timestamps after acquiring the mutex guarantees strictly serialized log output.

---

## Thread Synchronization Mechanisms

### Communication

Shared state is maintained using multiple flags passed by reference. These flags represent the current state of the simulation and allow coordination between threads.

### Race Condition Prevention

To protect shared data and ensure safe concurrent execution, mutexes are divided into five categories:

* **Coder Guards**
  One per coder. Protects coder-specific state.

* **Dongle Guards**
  One per dongle. Protects dongle-specific data.

* **Arg Guard**
  A single mutex safeguarding global simulation flags.

* **Printer Guard**
  Ensures serialized logging output.

* **Time Guard**
  Protects the array storing each coder’s last compile timestamp. Solely required for the EDF scheduler.

