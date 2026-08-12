# Function Stomping Injection
## Overview

Function stomping is an advanced code injection technique used to modify the behavior of a program by overwriting the memory of a legitimate function with custom code. This approach avoids creating new executable memory, making it stealthier compared to traditional methods that use APIs like `VirtualAlloc` or `VirtualAllocEx`.

The goal of this repository is to provide practical examples of this technique for educational purposes and help researchers and security professionals understand its mechanics.

- [Overview](#overview)
- [How It Works](#how-it-works)
- [Why Use Function Stomping?](#why-use-function-stomping)
- [Steps to Implement](#steps-to-implement)
- [Disclaimer](#disclaimer)
- [References](#references)

## How It Works

The process of function stomping can be summarized as follows:

1. **Identify a Sacrificial Function**:
   - Locate an existing function in the target process (e.g., functions in system libraries such as `kernel32.dll` or `ntdll.dll`).

2. **Overwrite the Function's Memory**:
   - Modify the memory where the function resides to replace its original logic with custom malicious code.

3. **Execute Malicious Code**:
   - When the overwritten function is called, it executes the custom code instead of its original behavior.

4. **(Optional) Restore Functionality**:
   - If stealth is critical, the original function can be restored after execution to avoid detection.

## Why Use Function Stomping?

Function stomping is a stealthy technique because it:
- **Avoids Allocating New Memory**: No new executable memory is allocated, reducing the chances of detection by security tools.
- **Uses Existing Code Locations**: Overwrites existing memory regions, blending into the program's normal memory layout.

## Steps to Implement

1. **Find the Target Function:**
   - Use tools like `GetProcAddress` or debugging utilities to locate the memory address of a function.

2. **Change Memory Permissions:**
   - Modify the memory region's permissions (e.g., using `VirtualProtect`) to make it writable and executable if necessary.

3. **Overwrite the Function:**
   - Replace the function's instructions with your custom shellcode or a jump to your payload.

4. **Trigger Execution:**
   - Call the modified function or trigger it indirectly, causing the malicious code to execute.
