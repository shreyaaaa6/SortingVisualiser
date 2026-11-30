# Sorting Algorithm Visualizer 📊

A full-stack, interactive **Sorting Algorithm Visualizer** built with a high-performance **C++17 backend** and a modern, responsive **Web Frontend**.

Watch how fundamental data structures and sorting algorithms organize data step by step with smooth, color-coded visual animations, live metrics, and interactive controls.

---

## 🚀 Features

* **5 Core Sorting Algorithms**:
  * 🫧 **Bubble Sort** (Adaptive with early-exit optimization)
  * 🎯 **Selection Sort** (Swap-minimized selection)
  * 🃏 **Insertion Sort** (Incremental shift and insert)
  * ⚡ **Merge Sort** (Divide-and-conquer recursive merging)
  * 🚀 **Quick Sort** (Lomuto partitioning with pivot tracking)
* **Custom Array Input**: Enter your own comma-separated array of any numbers with automatic input validation and scaling.
* **Interactive Playback Controls**:
  * **Start Sorting**: Initiates computation and playback.
  * **Pause / Resume**: Freeze and resume animations at any instant.
  * **Next Step**: Single-step through comparisons and swaps manually for debugging.
  * **Reset**: Restore the array to its initial unsorted state.
* **Live Performance Metrics**: Real-time counters for **Comparisons**, **Swaps / Writes**, and **Current Step Progress**.
* **Educational Complexity Reference**: Instant Big-O theory dashboard displaying Best, Average, Worst time complexity, and Space complexity for the selected algorithm.
* **Zero UI Lag / Non-Blocking**: C++ precomputes the sorting snapshots in milliseconds, completely decoupling computation from rendering.

---

## 🏛️ System Architecture

The application implements a decoupled **Client-Server Architecture with State Snapshotting**:

```mermaid
flowchart TD
    subgraph Frontend["Frontend (Browser)"]
        UI["UI Controls & Input"]
        State["Playback Controller (script.js)"]
        Canvas["Dynamic Bar Graph (Flexbox + CSS)"]
    end

    subgraph Backend["Backend (C++17 Server)"]
        HTTP["cpp-httplib Server (:8080)"]
        Validator["Input Sanitizer & Bounds Checker"]
        Engine["Sorting Engine (sorting.cpp)"]
        Recorder["State Snapshot Engine (Step struct)"]
        Serializer["Stream JSON Serializer"]
    end

    UI -->|1. Select Algorithm & Input Numbers| State
    State -->|2. POST /sort (CSV Numbers)| HTTP
    HTTP --> Validator
    Validator --> Engine
    Engine -->|Captures state on compare/swap| Recorder
    Recorder --> Serializer
    Serializer -->|3. JSON Array of Steps & Stats| State
    State -->|4. Timed Playback Loop (400ms)| Canvas
```

1. **Client** sends the chosen algorithm and array to the C++ server via `POST /sort`.
2. **Server** validates input, runs the algorithm, and captures a `Step` struct (operation type, indices $i$ and $j$, and an array copy) at every comparison or swap.
3. **Server** streams the snapshot list back as JSON.
4. **Client** plays through the snapshots using a fixed interval timer (`setInterval`), normalizing bar heights and applying smooth GPU-accelerated CSS transitions.

---

## 🧠 Supported Sorting Algorithms

### 1. 🫧 Bubble Sort
* **Concept**: Iteratively steps through the list, comparing adjacent items and swapping them if they are out of order. The largest unsorted element "bubbles" up to the end of the array on each pass.
* **Optimization**: Uses a `swapped` flag for early termination if an entire pass completes with zero swaps.
* **Visual Cue**: Two adjacent bars highlight yellow as they are compared, turn red and swap positions if inverted, and turn green as the sorted tail grows.
* **Complexity**:
  * **Best Case**: $O(n)$ *(already sorted)*
  * **Average Case**: $O(n^2)$
  * **Worst Case**: $O(n^2)$ *(reverse sorted)*
  * **Space Complexity**: $O(1)$ auxiliary
  * **Stability**: **Stable**

---

### 2. 🎯 Selection Sort
* **Concept**: Divides the list into a sorted and unsorted region. It repeatedly scans the unsorted region to find the minimum element and swaps it with the first unsorted item.
* **Optimization**: Guarantees at most $n - 1$ total swaps, minimizing write operations to memory.
* **Visual Cue**: Scans across the array with yellow comparison highlights, finds the minimum element, and executes a single red swap to position it.
* **Complexity**:
  * **Best Case**: $O(n^2)$
  * **Average Case**: $O(n^2)$
  * **Worst Case**: $O(n^2)$
  * **Space Complexity**: $O(1)$ auxiliary
  * **Stability**: **Unstable**

---

### 3. 🃏 Insertion Sort
* **Concept**: Iterates through the array, taking one element at a time (the "key") and shifting larger elements in the sorted subarray to the right until the correct position for the key is found.
* **Optimization**: Exceptionally efficient for small arrays or datasets that are already substantially sorted.
* **Visual Cue**: The key element is compared backwards against sorted elements; larger elements shift right (red) until the key drops into place.
* **Complexity**:
  * **Best Case**: $O(n)$ *(already sorted)*
  * **Average Case**: $O(n^2)$
  * **Worst Case**: $O(n^2)$ *(reverse sorted)*
  * **Space Complexity**: $O(1)$ auxiliary
  * **Stability**: **Stable**

---

### 4. ⚡ Merge Sort
* **Concept**: A recursive divide-and-conquer algorithm. It recursively splits the array into two halves until single-element subarrays remain, then merges adjacent subarrays back together in sorted order using temporary memory.
* **Optimization**: Guaranteed $O(n \log n)$ time regardless of input distribution.
* **Visual Cue**: Elements in left and right partitions are compared in pairs, then written sequentially back into the array in sorted order.
* **Complexity**:
  * **Best Case**: $O(n \log n)$
  * **Average Case**: $O(n \log n)$
  * **Worst Case**: $O(n \log n)$
  * **Space Complexity**: $O(n)$ auxiliary memory
  * **Stability**: **Stable**

---

### 5. 🚀 Quick Sort
* **Concept**: A divide-and-conquer algorithm that selects a "pivot" element (here, using the Lomuto partition scheme at `arr[high]`) and partitions the array such that elements smaller than the pivot precede it and elements greater follow it. It then recurses on the sub-partitions.
* **Optimization**: High cache locality and in-place partitioning make it one of the fastest general-purpose sorting algorithms in practice.
* **Visual Cue**: The pivot is highlighted, comparisons scan from left to right, and elements are swapped into their respective partition halves.
* **Complexity**:
  * **Best Case**: $O(n \log n)$
  * **Average Case**: $O(n \log n)$
  * **Worst Case**: $O(n^2)$ *(occurs with unbalanced partitions, e.g., already sorted array with last element as pivot)*
  * **Space Complexity**: $O(\log n)$ recursion stack
  * **Stability**: **Unstable**

---

### 📊 Algorithm Comparison Table

| Algorithm | Best Time | Average Time | Worst Time | Space | Stable | Method |
| :--- | :---: | :---: | :---: | :---: | :---: | :--- |
| **Bubble Sort** | $O(n)$ | $O(n^2)$ | $O(n^2)$ | $O(1)$ | Yes | Exchanging |
| **Selection Sort** | $O(n^2)$ | $O(n^2)$ | $O(n^2)$ | $O(1)$ | No | Selection |
| **Insertion Sort** | $O(n)$ | $O(n^2)$ | $O(n^2)$ | $O(1)$ | Yes | Insertion |
| **Merge Sort** | $O(n \log n)$ | $O(n \log n)$ | $O(n \log n)$ | $O(n)$ | Yes | Merging |
| **Quick Sort** | $O(n \log n)$ | $O(n \log n)$ | $O(n^2)$ | $O(\log n)$ | No | Partitioning |

---

## 🎨 Color Coding Legend

| Color | CSS Class | Meaning |
| :--- | :--- | :--- |
| **Soft Purple** (`#9873AE`) | `.default` | Unsorted / idle element |
| **Amber Yellow** (`#F2C14E`) | `.compare` | Elements currently being compared ($i$ and $j$) |
| **Coral Red** (`#ED7777`) | `.swap` | Elements currently swapping or being overwritten |
| **Emerald Green** (`#58B98A`) | `.sorted` | Final sorted array confirmation |

---

## 📁 Repository Structure

```text
SortingVisualizer/
├── backend/
│   ├── httplib.h         # Single-header C++ HTTP server library (cpp-httplib)
│   ├── main.cpp          # HTTP server, routing, request validation, and main entry point
│   └── sorting.cpp       # All 5 sorting algorithms and snapshot recording engine
├── frontend/
│   ├── index.html        # Clean, accessible UI markup and layout
│   ├── style.css         # UI aesthetics, color variables, flexbox bars, and transitions
│   └── script.js         # API integration, playback state machine, and DOM renderer
├── server.exe            # Pre-compiled standalone Windows executable
├── summary.md            # Detailed academic project documentation
└── README.md             # Project overview and quick start guide
```

---

## 🛠️ Getting Started

### Prerequisites
* **Windows OS** (Windows 10 or 11 recommended)
* **GCC / MinGW-w64** (with C++17 support) if you wish to compile from source.

---

### Option A: Run the Pre-compiled Binary (Quickest)

Open your terminal in the project root directory:

**PowerShell:**
```powershell
.\server.exe
```

**Command Prompt (cmd):**
```cmd
server.exe
```

Open your browser and navigate to:
👉 **[http://localhost:8080](http://localhost:8080)**

---

### Option B: Compile from Source

To compile a standalone binary that has zero external runtime DLL dependencies, run:

**PowerShell:**
```powershell
g++ -std=c++17 -static -static-libgcc -static-libstdc++ backend\main.cpp -o server.exe -lws2_32
.\server.exe
```

**Command Prompt:**
```cmd
g++ -std=c++17 -static -static-libgcc -static-libstdc++ backend\main.cpp -o server.exe -lws2_32
server.exe
```

> [!TIP]
> The `-lws2_32` flag links the Windows Sockets API required by `cpp-httplib`. The `-static` flags bundle all C++ runtimes directly into `server.exe` so it runs seamlessly on any machine.

---

## 🔌 REST API Specification

### Endpoint: `POST /sort`
Generates step-by-step sorting snapshots for a given input array.

#### Request
* **Content-Type**: `text/plain`
* **Body Format**:
  ```text
  <algorithm_name>
  <comma_separated_integers>
  ```
* **Example Body**:
  ```text
  bubble
  50,20,40,10,30
  ```

#### Response (`200 OK`)
* **Content-Type**: `application/json`
* **Schema**:
  ```json
  {
    "steps": [
      {
        "type": "compare",
        "i": 0,
        "j": 1,
        "array": [50, 20, 40, 10, 30]
      },
      {
        "type": "swap",
        "i": 0,
        "j": 1,
        "array": [20, 50, 40, 10, 30]
      }
    ],
    "comparisons": 10,
    "swaps": 7
  }
  ```

---

## 📜 License
This project is open-source and available under the [MIT License](LICENSE).
