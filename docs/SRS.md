# Software Requirements Specification (SRS)

* **Project:** Function Calculator
* **Author:** Polina Kuzovlieva
* **Version:** 1.0, November 2026  

A standalone C++ Windows console application that computes values of a piecewise mathematical function across an interval [a,b] with step h, supports keyboard and file input, validates parameters, and saves results to `results.txt`.

---
<br>

## 1. Purpose

### 1.1 Definitions of Variables and Parameters
| Symbol | Description |
| :--- | :--- |
| n | Integer upper bound parameter of the product and summation loops (7 <= n <= 140) |
| h | Positive step added to x at each iteration (h >= 0.0001) |
| a | Lower bound of the calculation interval for variable x (a <= b) |
| b | Upper bound of the calculation interval for variable x |
| x | Independent input variable evaluated across the interval [a, b] (argument of the function) |
| y | Calculated output value of the function |

### 1.2 System Overview 
The Mathematical Function Calculator is a standalone, single-user C++ console application developed for Windows. It automates the tabular calculation of a piecewise mathematical function (Variant № 13) across a user-defined interval $[a, b]$ with step $h$, validates all inputs, displays results on screen, and exports them to results.txt.

### Function (Variant № 13) 

<br>
<img width="637" height="226" alt="image" src="https://github.com/user-attachments/assets/b666e419-2303-4586-aaf7-8e7b0b350f5a" />
<br>

### 1.3 References 
* Books & Guidelines:
  1. Wiegers K., Beatty J., *Software Requirements*, 3rd Edition, Microsoft Press, 2013.
  2. Melnyk K.V., *Methodical Recommendation to Software Engineering Laboratory Practice*, Department of Software Engineering and Management Information Technologies, NTU "KhPI", Kharkiv, 2026.
* **System Diagrams ([charts/](../tree/main/charts)):**
  * Use Case Diagram
  * Use Case Scenarios (UC-01 – UC-10)
  * UML Activity Diagram
  * Console Wireframes
  * Flowchart Diagram

---
<br>

## 2. Overall Description

### 2.1 Product Perspective
The **Mathematical Function Calculator** is a standalone, self-contained Windows console application developed in C++. It operates independently as a single-user tool without relying on external servers, cloud services, or database management systems, interacting exclusively with the local operating system console and file system.

#### 2.1.1 System Interfaces
The application interacts directly with the host Windows operating system through standard input/output streams (`stdin`, `stdout`) and local file system handles (`std::ifstream`, `std::ofstream`) to read input datasets and generate calculation logs.

#### 2.1.2 User Interfaces
The software provides an interactive, text-based Command-Line Interface organized into modular screens: welcome screen (`Menu`), `MainMenu`, `CalculationsMenu`, `DataMenu`, `HelpMenu`, and `ExitMenu`. Screens use framed layouts, ANSI color highlighting (`green` headers, `cyan` hints and confirmations, `red` error alerts), confirmation dialogs before destructive actions, and consistent keyboard navigation (`'3'` to return to the Main Menu, `'q'` to return to the previous menu).

#### 2.1.3 Hardware Interfaces
The application requires a standard x86/x64 personal computer equipped with a standard keyboard for menu selection and parameter entry, and a display monitor capable of rendering a text console window.

#### 2.1.4 Software Interfaces
The system is developed in standard C++ (C++11 or higher) using Microsoft Visual Studio and standard libraries (`iostream`, `fstream`, `cmath`, `string`, `conio.h`). It uses the single-header `termcolor.hpp` library alongside the Windows Console API (`windows.h` with `ENABLE_VIRTUAL_TERMINAL_PROCESSING`) for color rendering, and standard `fstream` streams to read plain-text input files and write output to `results.txt`.

#### 2.1.5 Communication Interfaces
None. The application executes completely offline and does not implement network protocols, sockets, or external web APIs.

#### 2.1.6 Memory Constraints
The application maintains a lightweight memory footprint consuming less than 50 MB of RAM during execution. To prevent excessive memory allocation and console output overflow, the total number of calculation iterations is restricted to `(b - a) / h <= 10000` steps, and parameter `n` is bounded by `n <= 140`.

---

### 2.2 Design Constraints
The software is designed using a modular procedural architecture in C++ that separates user interface routing, input validation, mathematical evaluation of Variant № 13, and file persistence into discrete functions. The implementation is restricted to standard C++ console capabilities without third-party graphical user interface frameworks.

#### 2.2.1 Operations
The program follows an interactive single-user session lifecycle: it initializes virtual terminal processing, presents the welcome screen, and enters a continuous menu loop in `main()`. Calculated results are retained in session memory (`previous_results` and `has_data` state variables) so the user can view or export them later, until explicitly deleted via `clearData()` or until the session terminates through `ExitMenu()`.

#### 2.2.2 Site Adaptation Requirements
No complex installation procedure or site-specific environment configuration is required. The compiled executable runs directly in any Windows 10 or Windows 11 terminal supporting ANSI escape sequences, provided the user has read and write permissions in the working directory.

---

### 2.3 Product Functions
The application provides the following core capabilities:
* **Mathematical Evaluation:** Computes the piecewise function of Variant № 13 for user-defined integer parameter `n` (`7 <= n <= 140`), positive step `h` (`h >= 0.0001`), and interval `[a, b]` (`a <= b`).

**Console Execution Example:**

```text
Input n - parameter (7 <= n <= 140): 8
Input h - step (h >= 0.0001): 0.5
Input a - lower bound of the interval: -2
Input b - upper bound of the interval (a <= b): -1

x = -2      y = 13
x = -1.5    y = 11.125
x = -1      y = 7
```

**Saved Output File (`results.txt`):**
> x = -2.000000 | y = 13.000000  
> x = -1.500000 | y = 11.125000  
> x = -1.000000 | y = 7.000000  

---

### 2.4 User Characteristics
The intended users of the application are university students and software engineering instructors studying or evaluating numerical computation algorithms. Users are expected to have basic familiarity with navigating a Windows command-line menu and specifying local file paths; no programming knowledge is required to operate the compiled program.

---

### 2.5 Constraints, Assumptions, and Dependencies
* **Constraints:** The software must run offline as a Windows console application; parameter `n` must be an integer within `7 <= n <= 140`; interval bounds must satisfy `a <= b`; step size must satisfy `h >= 0.0001`; and grid size must not exceed `10000` iterations.
* **Assumptions:** Input files provided by the user are plain-text (.txt) or .csv encoded and contain four numeric values in the exact sequence n h a b without text headers. It is assumed that the host terminal supports ANSI color escape codes.
* **Dependencies:** Compilation depends on the presence of the `termcolor.hpp` header file in the project directory and standard Windows C++ runtime libraries.

---

## 2.6 Requirement Priority Levels

All functional and non-functional requirements in this project are prioritized using the following scale:

| Priority Level | Description |
| :--- | :--- |
| **High** | **Mandatory:** Essential capabilities and constraints required for the system to perform Variant № 13 calculations accurately, prevent crashes or arithmetic overflow, and pass core acceptance tests. |
| **Medium** | **Important:** Quality attributes and secondary workflows that ensure maintainability, clear visual feedback, and convenient data or session management. |
| **Low** | **Optional:** Auxiliary presentation details and informational prompts that improve user comfort without affecting calculation logic or system stability. |

---
<br>

## 3. Functional Requirements

## 3.1 Business Requirements (BR)
### BR-01 — Automated Piecewise Function Calculation
- **Type:** Business Requirement
- **Priority:** High
- **Source:** Teacher (Laboratory Assignment, Variant № 13)
- **Rationale:** Manual calculation of nested products and sums across multiple interval steps is time-consuming and prone to arithmetic errors.
- **Description:** The system shall automate the tabular calculation of the Variant № 13 piecewise mathematical function over a user-defined interval [a, b] with step h, displaying results in the console and exporting them to `results.txt`.
- **Preconditions:** A Windows environment capable of executing a compiled C++ console application is available.
- **Inputs:** Mathematical domain parameters (n, h, a, b) provided by the user via keyboard or file.
- **Expected Result:** Accurate (x, y) pairs are computed across [a, b], rendered on screen, and saved to `results.txt` upon confirmation.
- **Acceptance Criteria:**
  1. Calculated values match analytical solutions within `double` floating-point precision.
  2. Valid calculation grids (≤ 10000 steps) complete successfully.
- **Dependencies:** None
- **Status:** Implemented

---

## 3.2 User Requirements (UR)

### UR-01 — Menu Navigation
* **Type:** User Requirement
* **Priority:** High
* **Source:** Student (Developer)
* **Rationale:** Users need a simple and predictable way to access all application functions.
* **Description:** The user shall be able to navigate between application screens using the provided menu options.
* **Preconditions:** The application is running.
* **Inputs:** Menu commands (`1`–`4`, `3`, `q`).
* **Expected Result:** The requested screen is displayed.
* **Acceptance Criteria:**
  1. The user can access all available menus.
  2. Navigation options are displayed on supported screens.
  3. Invalid menu selections display an error message.
* **Dependencies:** `BR-01`
* **Status:** Implemented

---

### UR-02 — Calculation Data Input
* **Type:** User Requirement
* **Priority:** High
* **Source:** Student (Developer)
* **Rationale:** Users need to provide input data for calculations.
* **Description:** The user shall be able to provide calculation parameters either manually or from a file.
* **Preconditions:** The user has selected Run Calculations.
* **Inputs:** Parameter values (`n`, `h`, `a`, `b`) or an input file.
* **Expected Result:** Parameters are accepted and prepared for validation.
* **Acceptance Criteria:**
  1. The user can enter parameters from the keyboard.
  2. The user can load parameters from a file.
  3. Navigation commands are available during parameter entry.
* **Dependencies:** `BR-01`, `UR-01`
* **Status:** Implemented

---

### UR-03 — Invalid Input Notification
* **Type:** User Requirement
* **Priority:** High
* **Source:** Student (Developer)
* **Rationale:** Users need clear feedback when invalid data is provided.
* **Description:** The user shall receive informative error messages when invalid parameters or files are supplied.
* **Preconditions:** The user enters input data.
* **Inputs:** Invalid parameter values, invalid files, or unsupported input.
* **Expected Result:** The system reports the error and allows correction.
* **Acceptance Criteria:**
  1. Invalid numeric values generate an error message.
  2. Missing files generate an error message.
  3. The application continues running after validation failures.
* **Dependencies:** `UR-02`
* **Status:** Implemented

---

### UR-04 — Result Management
* **Type:** User Requirement
* **Priority:** Medium
* **Source:** Student (Developer)
* **Rationale:** Users need access to calculation results after execution.
* **Description:** The user shall be able to view and save calculation results.
* **Preconditions:** Calculations have been completed successfully.
* **Inputs:** Data management commands.
* **Expected Result:** Results are displayed or saved.
* **Acceptance Criteria:**
  1. Stored results can be viewed.
  2. Results can be exported to `results.txt`.
  3. The user receives confirmation after saving.
* **Dependencies:** `UR-02`
* **Status:** Implemented

---

### UR-05 — Data Reset
* **Type:** User Requirement
* **Priority:** Medium
* **Source:** Student (Developer)
* **Rationale:** Users may need to remove outdated session data.
* **Description:** The user shall be able to delete previously stored calculation results.
* **Preconditions:** Stored results are available.
* **Inputs:** Delete confirmation command.
* **Expected Result:** Stored results are removed from session memory.
* **Acceptance Criteria:**
  1. The user can clear stored results.
  2. Confirmation is required before deletion.
  3. Successful deletion is reported to the user.
* **Dependencies:** `UR-04`
* **Status:** Implemented

---

## 3.3 Functional Requirements (FR)

### FR-01 — Welcome Screen Display
* **Type:** Functional Requirement
* **Priority:** Low
* **Source:** Student (Developer) (`UR-01`)
* **Rationale:** Provides an entry point to the application.
* **Description:** `Menu()` shall display the welcome screen before access to the application is granted.
* **Preconditions:** The executable is launched.
* **Inputs:** User command.
* **Expected Result:** The welcome screen is displayed.
* **Acceptance Criteria:**
  1. The welcome message is displayed.
  2. The user is prompted to continue.
  3. Invalid input displays an error message.
* **Dependencies:** `main()`
* **Status:** Implemented

---

### FR-02 — Main Menu Navigation
* **Type:** Functional Requirement
* **Priority:** High
* **Source:** Student (Developer) (`UR-01`)
* **Rationale:** Provides access to all application functions.
* **Description:** `MainMenu()` shall allow navigation to the calculations menu, data menu, help menu, and exit menu.
* **Preconditions:** The welcome screen has been completed.
* **Inputs:** Menu command.
* **Expected Result:** The selected menu is displayed.
* **Acceptance Criteria:**
  1. Calculations menu can be opened.
  2. Data menu can be opened.
  3. Help menu can be opened.
  4. Exit menu can be opened.
* **Dependencies:** `Menu()`
* **Status:** Implemented

---

### FR-03 — Calculation Mode Selection
* **Type:** Functional Requirement
* **Priority:** Medium
* **Source:** Student (Developer) (`UR-02`)
* **Rationale:** Users need different methods for providing input data.
* **Description:** `CalculationsMenu()` shall allow users to select keyboard input or file input.
* **Preconditions:** The user selected Run Calculations.
* **Inputs:** Menu command.
* **Expected Result:** The selected calculation mode is activated.
* **Acceptance Criteria:**
  1. Keyboard input mode can be selected.
  2. File input mode can be selected.
  3. The user can return to the Main Menu.
* **Dependencies:** `MainMenu()`
* **Status:** Implemented

---

### FR-04 — Input File Selection
* **Type:** Functional Requirement
* **Priority:** Medium
* **Source:** Student (Developer) (`UR-02`)
* **Rationale:** A file must be selected before loading calculation parameters.
* **Description:** `runFileCalculations()` shall request an input file name from the user.
* **Preconditions:** File input mode is active.
* **Inputs:** File name or navigation command.
* **Expected Result:** The entered file name is accepted for loading.
* **Acceptance Criteria:**
  1. A file name can be entered.
  2. Command `q` returns to the previous menu.
  3. Command `3` returns to the Main Menu.
* **Dependencies:** `CalculationsMenu()`
* **Status:** Implemented

---

### FR-05 — File Parameter Loading
* **Type:** Functional Requirement
* **Priority:** High
* **Source:** Student (Developer) (`UR-02`)
* **Rationale:** Supports automated loading of calculation data.
* **Description:** `runFileCalculations()` shall read parameters `n`, `h`, `a`, and `b` from the selected file.
* **Preconditions:** A valid file was specified.
* **Inputs:** File contents.
* **Expected Result:** Parameters are loaded into memory.
* **Acceptance Criteria:**
  1. Values n, h, a, and b are loaded successfully.
  2. Missing values generate an error.
  3. Incorrect file format generates an error.
* **Dependencies:** `FR-04`
* **Status:** Implemented

---

### FR-06 — File Parameter Validation
* **Type:** Functional Requirement
* **Priority:** High
* **Source:** Student (Developer) (`UR-03`)
* **Rationale:** Prevents invalid calculations.
* **Description:** Parameters loaded from a file shall be validated before calculations begin.
* **Preconditions:** Parameters have been loaded successfully.
* **Inputs:** `n`, `h`, `a`, `b`.
* **Expected Result:** Valid parameters are accepted and invalid parameters are rejected.
* **Acceptance Criteria:**
  1. Invalid values are rejected.
  2. Range violations generate an error.
  3. Validation failures stop calculations.
* **Dependencies:** `FR-05`
* **Status:** Implemented

---

### FR-07 — File-Based Calculation
* **Type:** Functional Requirement
* **Priority:** High
* **Source:** Student (Developer) (`BR-01`)
* **Rationale:** Provides automated calculation using file data.
* **Description:** The system shall calculate function values using validated file parameters.
* **Preconditions:** File parameter validation completed successfully.
* **Inputs:** `n`, `h`, `a`, `b`.
* **Expected Result:** Function values are calculated and displayed.
* **Acceptance Criteria:**
  1. Function values are calculated correctly.
  2. Results are displayed on screen.
  3. Results are stored in memory.
* **Dependencies:** `FR-06`
* **Status:** Implemented

---

### FR-08 — Keyboard Parameter Input
* **Type:** Functional Requirement
* **Priority:** High
* **Source:** Student (Developer) (`UR-02`)
* **Rationale:** Users need to provide calculation parameters manually.
* **Description:** `runCalculations()` shall request parameter values from the user.
* **Preconditions:** Keyboard input mode is active.
* **Inputs:** `n`, `h`, `a`, `b`.
* **Expected Result:** Parameters are collected for validation.
* **Acceptance Criteria:**
  1. Parameter `n` can be entered.
  2. Parameters `a` and `b` can be entered.
  3. Step `h` can be entered.
* **Dependencies:** `CalculationsMenu()`
* **Status:** Implemented

----

### FR-09 — Keyboard Parameter Validation
* **Type:** Functional Requirement
* **Priority:** High
* **Source:** Student (Developer) (`UR-03`)
* **Rationale:** Prevents invalid calculations and runtime errors.
* **Description:** User-entered parameters shall be validated before calculations begin.
* **Preconditions:** The user entered parameter values.
* **Inputs:** `n`, `h`, `a`, `b`.
* **Expected Result:** Valid parameters are accepted and invalid parameters are rejected.
* **Acceptance Criteria:**
  1. Non-numeric values are rejected.
  2. Values outside allowed ranges are rejected.
  3. Validation failures display an error message.
* **Dependencies:** `FR-08`
* **Status:** Implemented

---

### FR-10 — Keyboard-Based Calculation
* **Type:** Functional Requirement
* **Priority:** High
* **Source:** Student (Developer) (`BR-01`)
* **Rationale:** Provides function evaluation using manually entered parameters.
* **Description:** The system shall calculate function values using validated keyboard parameters.
* **Preconditions:** Keyboard parameter validation completed successfully.
* **Inputs:** `n`, `h`, `a`, `b`.
* **Expected Result:** Function values are calculated and displayed.
* **Acceptance Criteria:**
  1. Function values are calculated correctly.
  2. Results are displayed on screen.
  3. Results are stored in memory.
* **Dependencies:** `FR-09`
* **Status:** Implemented

---

### FR-11 — Result Storage
* **Type:** Functional Requirement
* **Priority:** Medium
* **Source:** Student (Developer) (`UR-04`)
* **Rationale:** Results must remain available after calculations are completed.
* **Description:** The system shall store generated calculation results in session memory.
* **Preconditions:** Calculations completed successfully.
* **Inputs:** Generated `(x, y)` pairs.
* **Expected Result:** Results are available during the current application session.
* **Acceptance Criteria:**
  1. Results are stored in `previous_results`.
  2. `has_data` is set to `true`.
  3. Stored results remain available until deletion or application exit.
* **Dependencies:** `FR-07`, `FR-10`
* **Status:** Implemented

---

### FR-12 — Result Export
* **Type:** Functional Requirement
* **Priority:** High
* **Source:** Student (Developer) (`UR-04`, `UC-04`, `UC-05`)
* **Rationale:** Users may need to preserve results after program termination.
* **Description:** `askToSaveFile()` shall save stored calculation results to `results.txt`.
* **Preconditions:** Stored results are available.
* **Inputs:** Save confirmation command.
* **Expected Result:** Results are written to `results.txt`.
* **Acceptance Criteria:**
  1. Selecting `1` saves results to `results.txt`.
  2. Save completion is confirmed with a message.
  3. Save failures generate an error message.
* **Dependencies:** `FR-11`
* **Status:** Implemented

---

### FR-13 — Result Viewing
* **Type:** Functional Requirement
* **Priority:** Medium
* **Source:** Student (Developer) (`UR-04`, `UC-07`, `UC-08`)
* **Rationale:** Users need access to previous calculation results.
* **Description:** `DataMenu()` shall display stored calculation results.
* **Preconditions:** Stored results are available.
* **Inputs:** Menu command.
* **Expected Result:** Results are displayed on screen.
* **Acceptance Criteria:**
  1. Existing results are displayed.
  2. Empty storage generates an informational message.
  3. Displayed results can be exported.
* **Dependencies:** `FR-11`
* **Status:** Implemented

---

### FR-14 — Result Deletion
* **Type:** Functional Requirement
* **Priority:** Medium
* **Source:** Student (Developer) (`UR-05`, `UC-09`)
* **Rationale:** Users need a way to remove outdated session data.
* **Description:** `clearData()` shall remove stored calculation results after user confirmation.
* **Preconditions:** Stored results are available.
* **Inputs:** Confirmation command.
* **Expected Result:** Stored results are removed from memory.
* **Acceptance Criteria:**
  1. Selecting `1` clears stored results.
  2. `has_data` is set to `false`.
  3. A success message is displayed.
* **Dependencies:** `DataMenu()`
* **Status:** Implemented

---

### FR-15 — Help Information Display
* **Type:** Functional Requirement
* **Priority:** Low
* **Source:** Student (Developer) (`UR-01`, `UC-06`)
* **Rationale:** Users require guidance when operating the application.
* **Description:** `HelpMenu()` shall display usage instructions and the Variant № 13 mathematical formula.
* **Preconditions:** The user selected Help.
* **Inputs:** Menu command.
* **Expected Result:** Help information is displayed.
* **Acceptance Criteria:**
  1. Data input instructions are displayed.
  2. Data management instructions are displayed.
  3. Variant № 13 formula information is displayed.
* **Dependencies:** `MainMenu()`
* **Status:** Implemented

---

### FR-16 — Exit Confirmation
* **Type:** Functional Requirement
* **Priority:** Medium
* **Source:** Student (Developer) (`UR-01`, `UC-10`)
* **Rationale:** Prevents accidental application termination.
* **Description:** `ExitMenu()` shall request confirmation before the application is closed.
* **Preconditions:** The user selected Exit.
* **Inputs:** Confirmation command.
* **Expected Result:** The program exits or returns to the Main Menu.
* **Acceptance Criteria:**
  1. Selecting `1` terminates the application.
  2. Selecting `2` returns to the Main Menu.
  3. Invalid input generates an error message.
* **Dependencies:** `MainMenu()`
* **Status:** Implemented
  
---
<br>

## 4. Non-Functional Requirements 

## 4.1 Business / Domain Rules (BRULE)

### BRULE-01 — Parameter n Domain Bounds
* **Type:** Business / Domain Rule
* **Priority:** High
* **Source:** Teacher (Methodical Recommendation, Variant № 13 Formula) / Student (Developer)
* **Rationale:** In the x < 0 branch, the product index runs from i = 4 to n - 3, requiring n - 3 ≥ 4, therefore n ≥ 7. The upper bound n ≤ 140 prevents numeric overflow in `double` precision.
* **Description:** The system shall enforce that parameter `n` is a whole integer satisfying `7 <= n <= 140` via `Validator::checkInt()` and `Validator::checkLimits()`.
* **Preconditions:** The user is entering or loading parameter `n`.
* **Inputs:** Numeric value for `n`.
* **Expected Result:** Values within `7 <= n <= 140` are accepted; values `< 7`, `> 140`, or fractional numbers are rejected with a red error message.
* **Acceptance Criteria:**
  1. Entering `n = 6` or `n = 141` throws `"Error: 'n' must be between 7 and 140!"` and re-prompts.
  2. Entering `n = 8.5` is rejected by `Validator::checkInt()` with `"Error: Parameter 'n' must be a whole integer!"`.
  3. Entering `n = 7` and `n = 140` succeeds.
* **Dependencies:** `FR-06`, `FR-09`
* **Status:** Implemented

---

### BRULE-02 — Interval Bounds
* **Type:** Business / Domain Rule
* **Priority:** High
* **Source:** Teacher (Methodical Recommendation, Numerical Computation Rules)
* **Rationale:** A valid calculation interval requires a lower bound that does not exceed the upper bound and stays within safe numeric boundaries.
* **Description:** The system shall enforce that the interval bounds satisfy `-1000000 <= a <= b <= 1000000` via `Validator::checkLimits()`.
* **Preconditions:** The user is entering or loading interval bounds.
* **Inputs:** `a`, `b`.
* **Expected Result:** Valid interval bounds are accepted and out-of-range or inverted bounds are rejected.
* **Acceptance Criteria:**
  1. Entering `a > b` throws `"Error: Lower bound 'a' cannot be greater than 'b'!"`.
  2. Entering `a < -1000000` or `b > 1000000` throws `"Error: Bounds 'a' and 'b' must be in [-1000000, 1000000]!"`.
  3. Entering `a <= b` within `[-1000000, 1000000]` is accepted.
* **Dependencies:** `FR-06`, `FR-09`
* **Status:** Implemented

---

### BRULE-03 — Step Size Constraint
* **Type:** Business / Domain Rule
* **Priority:** High
* **Source:** Teacher (Methodical Recommendation, Numerical Computation Rules)
* **Rationale:** A positive step value above the minimum precision threshold is required for stable interval iteration.
* **Description:** The system shall enforce that the calculation step `h` satisfies `h >= 0.0001` via `Validator::checkLimits()`.
* **Preconditions:** The user is entering or loading parameter `h`.
* **Inputs:** `h`.
* **Expected Result:** Values `h >= 0.0001` are accepted and smaller or non-positive values are rejected.
* **Acceptance Criteria:**
  1. Entering `h <= 0` throws `"Error: Step 'h' must be greater than 0!"`.
  2. Entering `0 < h < 0.0001` throws `"Error: Step 'h' is too small (minimum is 0.0001)!"`.
  3. Entering `h >= 0.0001` is accepted.
* **Dependencies:** `FR-06`, `FR-09`
* **Status:** Implemented

---

### BRULE-04 — Maximum Iteration Limit
* **Type:** Business / Domain Rule
* **Priority:** High
* **Source:** Student (Developer)
* **Rationale:** Excessive iteration counts may negatively affect performance and console output responsiveness.
* **Description:** The system shall enforce that the total number of calculation iterations does not exceed `10000` (`(b - a) / h <= 10000`).
* **Preconditions:** Input parameters have been provided.
* **Inputs:** `a`, `b`, `h`.
* **Expected Result:** Acceptable iteration counts are processed and excessive iteration counts are rejected.
* **Acceptance Criteria:**
  1. Calculations with `(b - a) / h <= 10000` are allowed.
  2. Calculations with `(b - a) / h > 10000` throw `"Error: Step 'h' is too small for this interval (max 10000 steps)!"`.
* **Dependencies:** `FR-06`, `FR-09`
* **Status:** Implemented

---

## 4.2 Quality Attributes (QA)

### QA-01 — Performance
* **Type:** Quality Attribute (Performance)
* **Priority:** Medium
* **Source:** Student (Developer) / Teacher
* **Rationale:** The application should provide responsive execution.
* **Description:** For any valid dataset within supported limits, the application shall complete calculations and result export within 3.0 seconds.
* **Preconditions:** Executed on a standard Windows PC.
* **Inputs:** Valid calculation parameters.
* **Expected Result:** Calculations and export complete within the specified limit.
* **Acceptance Criteria:**
  1. Calculation and export complete within 3.0 seconds.
* **Dependencies:** `FR-07`, `FR-10`, `FR-12`
* **Status:** Implemented

---

### QA-02 — Reliability
* **Type:** Quality Attribute (Reliability)
* **Priority:** High
* **Source:** Teacher (Methodical Recommendation, Testing of Code) / Student (Developer)
* **Rationale:** The application should continue operating after invalid user actions.
* **Description:** The application shall handle invalid input, missing files and arithmetic errors without unexpected termination.
* **Preconditions:** Application execution is in progress.
* **Inputs:** Invalid values, invalid files or calculation errors.
* **Expected Result:** Errors are handled and the application remains operational.
* **Acceptance Criteria:**
  1. Invalid numeric input does not terminate the application.
  2. Missing files do not terminate the application.
  3. Overflow conditions do not terminate the application.
* **Dependencies:** `SR-01`, `SR-02`
* **Status:** Implemented

---

### QA-03 — Maintainability
* **Type:** Quality Attribute (Maintainability)
* **Priority:** Medium
* **Source:** Teacher (Methodical Recommendation, Coding of Domain)
* **Rationale:** Modular code simplifies future modifications and testing.
* **Description:** The application shall separate user interface, validation, calculation and file-processing logic into dedicated functions.
* **Preconditions:** Source code is available.
* **Inputs:** Source code structure.
* **Expected Result:** Individual responsibilities are isolated into separate functions.
* **Acceptance Criteria:**
  1. Major workflows are implemented in dedicated functions.
  2. Function responsibilities are clearly separated.
* **Dependencies:** `CON-01`
* **Status:** Implemented

---

### QA-04 — Usability
* **Type:** Quality Attribute (Usability)
* **Priority:** Low
* **Source:** Student (Developer)
* **Rationale:** Consistent interaction improves usability.
* **Description:** The application shall provide consistent navigation, visual feedback and confirmation dialogs.
* **Preconditions:** The application is running.
* **Inputs:** User commands.
* **Expected Result:** Navigation and feedback remain consistent across all screens.
* **Acceptance Criteria:**
  1. Navigation keys behave consistently.
  2. Error messages are visually distinguishable.
  3. Destructive actions require confirmation.
* **Dependencies:** `EI-01`
* **Status:** Implemented

---

## 4.3 External Interfaces (EI)

### EI-01 — Console User Interface (Wireframes)
* **Type:** External Interface (User Interface)
* **Priority:** Medium
* **Source:** Student (Developer) (Design Wireframes)
* **Rationale:** Defines the layout and keyboard interaction protocol for the text-based screens.
* **Description:** The program shall interact with the user through a framed Command-Line Interface using `termcolor.hpp` color sequences and `std::cin` prompts matching the Figma wireframes.
* **Preconditions:** Windows console with `ENABLE_VIRTUAL_TERMINAL_PROCESSING` enabled.
* **Inputs:** Keyboard characters and strings.
* **Expected Result:** Framed menus and `(x, y)` output blocks render with aligned borders.
* **Acceptance Criteria:**
  1. All 10 wireframe screens render cleanly and accept expected navigation keys.
* **Dependencies:** `CON-01`, `QA-04`
* **Status:** Implemented

---

### EI-02 — Local File System Interface
* **Type:** External Interface (Software / File Interface)
* **Priority:** High
* **Source:** Teacher (Methodical Recommendation, Coding of Domain) / Student (Developer)
* **Rationale:** Required to support file-based parameter loading from `.txt`/`.csv` files and saving of results.
* **Description:** The program shall use `Calculator::readNextWord()` (`std::ifstream`) to read four numeric tokens (`n`, `h`, `a`, `b`) separated by whitespace/newlines in `.txt` files or semicolons/commas in `.csv` files, and `Calculator::saveToFile()` (`std::ofstream`) to export formatted results to `results.txt`.
* **Preconditions:** Working directory has read/write file permissions.
* **Inputs:** Input file stream (`n`, `h`, `a`, `b`) and `previous_results` buffer.
* **Expected Result:** Input parameters are parsed accurately, and `results.txt` is written in `x = ... | y = ...` format.
* **Acceptance Criteria:**
  1. Reading a `.txt` file containing `8 0.5 -2 2` or a `.csv` file containing `8;0.5;-2;2` loads $n=8, h=0.5, a=-2, b=2$.
  2. Unsupported file extensions (e.g. `.xlsx`, `.exe`) are rejected by `Validator::checkFileFormat()`.
  3. Confirming save writes `results.txt` readable by standard text editors.
* **Dependencies:** `FR-05`, `FR-12`
* **Status:** Implemented

---

### EI-03 — Hardware Interface
* **Type:** External Interface (Hardware Interface)
* **Priority:** Low
* **Source:** Student (Developer)
* **Rationale:** Defines the physical peripherals required to run the console executable.
* **Description:** The application shall run on a standard x86/x64 personal computer equipped with a keyboard for input and a display monitor for console output.
* **Preconditions:** Standard PC hardware running Windows.
* **Inputs:** Standard keyboard interrupts.
* **Expected Result:** Text input and output operate without specialized hardware.
* **Acceptance Criteria:**
  1. Executable runs on any standard Windows desktop or laptop.
* **Dependencies:** `CON-01`
* **Status:** Implemented

---

## 4.4 System Requirements (SR)

### SR-01 — Double Precision and Overflow Protection
* **Type:** System Requirement
* **Priority:** High
* **Source:** Student (Developer)
* **Rationale:** Nested sums and products grow rapidly for large $n$ and $x$, risking floating-point `INF` or `NaN`.
* **Description:** The calculation engine (`Calculator::calculateY()`) shall compute all intermediate sums, products, and final values in `double` precision and check `isinf(product)` at every multiplication step.
* **Preconditions:** Evaluation loop is running for a point $x \in [a, b]$.
* **Inputs:** Intermediate `product` and final `y` values.
* **Expected Result:** Numeric overflow throws an exception caught by `executeCalculationLoop()`, prints `"Error: Arithmetic overflow! Result 'y' is too large. Try smaller 'n'!"` in red, and logs `"OVERFLOW"` in `previous_results`.
* **Acceptance Criteria:**
  1. When an overflow condition occurs (e.g. `n = 100, x = 1.0`), `isinf()` detects it and throws an error message without crashing.
* **Dependencies:** `FR-07`, `FR-10`
* **Status:** Implemented

---

### SR-02 — Input Buffer and Token Validation
* **Type:** System Requirement
* **Priority:** High
* **Source:** Student (Developer)
* **Rationale:** Prevents `std::cin` fail-bit lockups, buffer overflows, or partial reads (such as `12abc`, `0,5`, or fractional `n`).
* **Description:** Keyboard input routines (`inputInt()`, `inputDouble()`) shall read lines safely into fixed buffers via `cin.getline()`, reset overflow states via `cin.clear()` / `cin.ignore()`, and validate character-by-character syntax via `Validator::checkInt()` and `Validator::checkDouble()`.
* **Preconditions:** Program is reading user or file input.
* **Inputs:** Raw character buffer.
* **Expected Result:** Invalid tokens are rejected with specific error messages and the user is re-prompted.
* **Acceptance Criteria:**
  1. Entering `"abc"`, `"-"`, or `"   "` for integer $n$ triggers a red validation error without crashing.
  2. Entering `"0,5"` with a comma instead of a dot is rejected with `"Error: Use a dot '.' instead of a comma ','!"`.
* **Dependencies:** `FR-06`, `FR-09`, `QA-02`
* **Status:** Implemented

---

## 4.5 Constraints (CON)

### CON-01 — Visual Studio C++ Windows Console Stack
* **Type:** Technical Constraint
* **Priority:** Medium
* **Source:** Teacher (Methodical Recommendation, Coding of Domain)
* **Rationale:** Aligns implementation with the C++ course environment in Microsoft Visual Studio.
* **Description:** The program shall be implemented in standard C++ (C++11 or higher) as a Visual Studio Windows Console Application using standard libraries (`iostream`, `fstream`, `cmath`, `string`, `conio.h`), `termcolor.hpp`, and Windows Console API (`windows.h` with `ENABLE_VIRTUAL_TERMINAL_PROCESSING`).
* **Preconditions:** Windows 10/11 OS and MSVC or `g++` compiler.
* **Inputs:** Source files (`main.cpp`, `termcolor.hpp`).
* **Expected Result:** Clean compilation into a native Windows `.exe` binary.
* **Acceptance Criteria:**
  1. Project builds with zero errors in Visual Studio on Windows.
* **Dependencies:** None.
* **Status:** Implemented

---

### CON-02 — Offline Single-User Execution
* **Type:** Operational Constraint
* **Priority:** Low
* **Source:** Teacher / Student (Developer)
* **Rationale:** Guarantees standalone portability without external servers or third-party GUI dependencies.
* **Description:** The application shall run completely offline as a standalone console process without databases, network sockets, or external GUI frameworks.
* **Preconditions:** Compiled executable is stored locally.
* **Inputs:** Local keyboard and file system only.
* **Expected Result:** All features operate identically without network access.
* **Acceptance Criteria:**
  1. Program runs and saves `results.txt` with internet access disabled.
* **Dependencies:** `CON-01`
* **Status:** Implemented

---
<br>

## 5. Requirements Traceability Matrix

### 5.1 Traceability Matrix

| ID | Associated Requirement(s) | Description | Design Artifact | Software Module | Test Case | Status |
| :--- | :------------------------ | :--- | :--- | :--- | :--- | :--- |
| **BR-01** | — | Automate calculation of the Variant № 13 piecewise function | Formula Variant № 13 | `Calculator::calculateY` (`Calculator.h`) | `TC-01`, `TC-02`, `TC-03` | Implemented |
| **UR-01** | `BR-01` | Menu Navigation | Use Cases, Navigation Structure | `Menu()`, `MainMenu()`, `HelpMenu()`, `ExitMenu()` (`main.cpp`) | Manual UI Test | Implemented |
| **UR-02** | `BR-01` | Calculation Data Input | Input Workflow | `CalculationsMenu()`, `runFileCalculations()`, `runCalculations()` | `TC-06`, `TC-07`, `TC-15`, `TC-19` | Implemented |
| **UR-03** | `BR-01` | Invalid Input Notification | Validation Rules | `Validator` class (`Calculator.h`) | `TC-05`, `TC-08`, `TC-12`, `TC-14`, `TC-16`–`TC-18`, `TC-20`, `TC-21`, `TC-23`–`TC-27` | Implemented |
| **UR-04** | `BR-01` | Result Management | Data Management Workflow | `DataMenu()`, `askToSaveFile()`, `Calculator::saveToFile` | `TC-09` | Implemented |
| **UR-05** | `UR-04` | Data Reset | Data Management Workflow | `clearData()` (`main.cpp`) | Manual UI Test | Implemented |
| **FR-01** | `UR-01` | Welcome Screen Display | Entry Screen | `Menu()` (`main.cpp`) | Manual UI Test | Implemented |
| **FR-02** | `UR-01` | Main Menu Navigation | Main Navigation | `MainMenu()` (`main.cpp`) | Manual UI Test | Implemented |
| **FR-03** | `UR-02` | Calculation Mode Selection | Calculations Menu | `CalculationsMenu()` (`main.cpp`) | Manual UI Test | Implemented |
| **FR-04** | `UR-02` | Input File Selection | File Input Workflow | `runFileCalculations()`, `Validator::checkFileFormat` | `TC-10`–`TC-14` | Implemented |
| **FR-05** | `UR-02` | File Parameter Loading | File Processing Workflow | `Calculator::readNextWord` (`Calculator.h`) | `TC-05`, `TC-06`, `TC-07`, `TC-08` | Implemented |
| **FR-06** | `UR-03` | File Parameter Validation | Validation Logic | `Validator::checkInt`, `checkDouble`, `checkLimits` | `TC-15`–`TC-27` | Implemented |
| **FR-07** | `BR-01` | File-Based Calculation | Calculation Workflow | `Calculator::calculateY`, `executeCalculationLoop()` | `TC-01`, `TC-02`, `TC-03` | Implemented |
| **FR-08** | `UR-02` | Keyboard Parameter Input | Keyboard Input Workflow | `runCalculations()`, `inputInt()`, `inputDouble()` | Manual UI Test | Implemented |
| **FR-09** | `UR-03` | Keyboard Parameter Validation | Validation Logic | `Validator::checkInt`, `checkDouble`, `checkLimits` | `TC-15`–`TC-27` | Implemented |
| **FR-10** | `BR-01` | Keyboard-Based Calculation | Calculation Workflow | `Calculator::calculateY`, `executeCalculationLoop()` | `TC-01`, `TC-02`, `TC-03` | Implemented |
| **FR-11** | `UR-04` | Result Storage | Session Data Management | `previous_results`, `has_data` (`main.cpp`) | `TC-01`, `TC-02`, `TC-03` | Implemented |
| **FR-12** | `UR-04` | Result Export | Export Workflow | `askToSaveFile()`, `Calculator::saveToFile` | `TC-09` | Implemented |
| **FR-13** | `UR-04` | Result Viewing | Data Management Workflow | `DataMenu()`, `showPreviousResults()` | Manual UI Test | Implemented |
| **FR-14** | `UR-05` | Result Deletion | Data Management Workflow | `clearData()` (`main.cpp`) | Manual UI Test | Implemented |
| **FR-15** | `UR-01` | Help Information Display | Help Screen | `HelpMenu()`, `printFormulae()` | Manual UI Test | Implemented |
| **FR-16** | `UR-01` | Exit Confirmation | Exit Workflow | `ExitMenu()` (`main.cpp`) | Manual UI Test | Implemented |
| **BRULE-01** | `FR-06`, `FR-09` | Integer parameter `n` must satisfy `7 <= n <= 140` | Validation Rules | `Validator::checkInt`, `Validator::checkLimits` | `TC-15`, `TC-16`, `TC-22`, `TC-23` | Implemented |
| **BRULE-02** | `FR-06`, `FR-09` | Interval bounds must satisfy `a <= b` and `[-1000000, 1000000]` | Validation Rules | `Validator::checkLimits` (`Calculator.h`) | `TC-22`, `TC-24`, `TC-26` | Implemented |
| **BRULE-03** | `FR-06`, `FR-09` | Step value must satisfy `h >= 0.0001` | Validation Rules | `Validator::checkLimits` (`Calculator.h`) | `TC-22`, `TC-27` | Implemented |
| **BRULE-04** | `FR-06`, `FR-09` | Total number of iterations must not exceed `10000` | Validation Rules | `Validator::checkLimits` (`Calculator.h`) | `TC-22`, `TC-25` | Implemented |
| **QA-01** | `BR-01` | Performance | Quality Attribute Specification | `Calculator` class (`Calculator.h`) | `TC-01`–`TC-03`, `TC-09` | Implemented |
| **QA-02** | `SR-01`, `SR-02` | Reliability | Error Handling Design | `Validator` & `Calculator` exception handling | `TC-04`, `TC-05`, `TC-14`, `TC-16`–`TC-18`, `TC-20`, `TC-21`, `TC-23`–`TC-27` | Implemented |
| **QA-03** | `CON-01` | Maintainability | Software Architecture | Modular separation (`Calculator.h`, `main.cpp`) | `TC-01`–`TC-27` | Implemented |
| **QA-04** | `EI-01` | Usability | Console Interface Design | Menu routing & ANSI colors (`main.cpp`) | Manual UI Test | Implemented |
| **EI-01** | `UR-01` | Console User Interface | Interface Design | `std::cout`, `std::cin`, `termcolor.hpp` | Manual UI Test | Implemented |
| **EI-02** | `FR-05`, `FR-12` | Local File System Interface | File Processing Workflow | `Calculator::readNextWord`, `Calculator::saveToFile` | `TC-06`, `TC-07`, `TC-09` | Implemented |
| **EI-03** | `CON-01` | Hardware Interface | Environment Specification | Windows Console I/O | Manual UI Test | Implemented |
| **SR-01** | `FR-07`, `FR-10` | Double Precision and Overflow Protection | Calculation Logic | `Calculator::calculateY` (`isinf` check) | `TC-04` | Implemented |
| **SR-02** | `FR-06`, `FR-09` | Input Stream State Validation | Validation Logic | `Validator::checkInt`, `checkDouble`, `inputInt` | `TC-16`–`TC-18`, `TC-20`, `TC-21` | Implemented |
| **CON-01** | `BR-01` | Visual Studio C++ Windows Console Stack | Technical Specification | `main.cpp`, `Calculator.h`, `termcolor.hpp` | Build & `TC-01`–`TC-27` | Implemented |
| **CON-02** | `CON-01` | Offline Single-User Execution | Deployment Specification | Standalone `.exe` | `TC-09` | Implemented |

---

### 5.2 Unit Test Cases Mapping (`UnitTests.cpp`)

| Test ID | Unit Test Method | Target Class & Method |
| :--- | :--- | :--- |
| **TC-01** | `calculateY_n7andxMinus3_12returned` | `Calculator::calculateY` |
| **TC-02** | `calculateY_n7andx0_9e21returned` | `Calculator::calculateY` |
| **TC-03** | `calculateY_n7andx2_6e21returned` | `Calculator::calculateY` |
| **TC-04** | `calculateY_n100andx1_exceptionThrown` | `Calculator::calculateY` |
| **TC-05** | `readNextWord_tooLongToken_exceptionThrown` | `Calculator::readNextWord` |
| **TC-06** | `readNextWord_txtStream_wordsRead` | `Calculator::readNextWord` |
| **TC-07** | `readNextWord_csvStream_wordsRead` | `Calculator::readNextWord` |
| **TC-08** | `readNextWord_emptyStream_falseReturned` | `Calculator::readNextWord` |
| **TC-09** | `saveToFile_validData_trueReturned` | `Calculator::saveToFile` |
| **TC-10** | `checkExtension_uppercaseCsv_trueReturned` | `Validator::checkExtension` |
| **TC-11** | `checkFileFormat_validCsv_exceptionNotThrown` | `Validator::checkFileFormat` |
| **TC-12** | `checkExtension_wrongExe_falseReturned` | `Validator::checkExtension` |
| **TC-13** | `checkFileFormat_validTxt_exceptionNotThrown` | `Validator::checkFileFormat` |
| **TC-14** | `checkFileFormat_invalidXlsx_exceptionThrown` | `Validator::checkFileFormat` |
| **TC-15** | `checkInt_valid10_exceptionNotThrown` | `Validator::checkInt` |
| **TC-16** | `checkInt_lettersAbc_exceptionThrown` | `Validator::checkInt` |
| **TC-17** | `checkInt_signOnly_exceptionThrown` | `Validator::checkInt` |
| **TC-18** | `checkInt_emptyString_exceptionThrown` | `Validator::checkInt` |
| **TC-19** | `checkDouble_valid0dot5_exceptionNotThrown` | `Validator::checkDouble` |
| **TC-20** | `checkDouble_comma0comma5_exceptionThrown` | `Validator::checkDouble` |
| **TC-21** | `checkDouble_symbolsOnly_exceptionThrown` | `Validator::checkDouble` |
| **TC-22** | `checkLimits_validParams_exceptionNotThrown` | `Validator::checkLimits` |
| **TC-23** | `checkLimits_n5_exceptionThrown` | `Validator::checkLimits` |
| **TC-24** | `checkLimits_aGreaterThanB_exceptionThrown` | `Validator::checkLimits` |
| **TC-25** | `checkLimits_tooManySteps_exceptionThrown` | `Validator::checkLimits` |
| **TC-26** | `checkLimits_outOfBoundsA_exceptionThrown` | `Validator::checkLimits` |
| **TC-27** | `checkLimits_stepTooSmall_exceptionThrown` | `Validator::checkLimits` |


