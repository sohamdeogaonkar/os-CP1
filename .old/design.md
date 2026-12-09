# CoreSim Presentation Design Specification (`design.md`)

## 1. Canvas & Global Geometry Specifications

- **Canvas Resolution**: `1920 x 1080` pixels (Aspect Ratio: 16:9 widescreen).
- **Coordinate Origin**: `(0, 0)` is the top-left corner of the canvas.
- **Safe Margins**:
  - **Left Margin**: `100px` (`X >= 100px`)
  - **Right Margin**: `100px` (`X + width <= 1820px`)
  - **Top Margin**: `50px` (`Y >= 50px`)
  - **Bottom Margin**: `60px` (`Y + height <= 1020px`)
- **Uniform Content Safe Zone**: `X ∈ [100, 1820]`, `Y ∈ [50, 1020]`.
  - Content bounding box limit: Maximum `width = 1720px`, Maximum `height = 970px`.
- **Zero Overflow Guarantee**:
  - Absolute canvas boundary constraints:
    - `left >= 0`
    - `top >= 0`
    - `left + width <= 1920`
    - `top + height <= 1080`
  - Safe margin constraint: All primary text blocks and visual content must remain within `top + height <= 1020` to guarantee at least 60px of breathing room at the bottom of the canvas.
  - Zero text boxes, decorative shapes, lines, or diagram frames may extend beyond the 1920x1080 canvas boundaries on any of the 10 slides.

---

## 2. Universal Header Bounding Box (Slides 2–10)

Every content slide (Slides 2 through 10) must share an identical, mathematically centered header element:

- **`left`**: `100px`
- **`top`**: `50px`
- **`width`**: `1720px`
- **`height`**: `75px`
- **`fontSize`**: `48px`
- **`fontWeight`**: `"bold"`
- **`color`**: `"#111827"` (Charcoal Text)
- **`textAlign`**: `"center"` (Mathematically centered at canvas midpoint `X = 960px`)
- **`lineHeight`**: `1.2`

*(Note: On Slide 2, where the header was previously missing or merged into the body, a dedicated header element must be placed using these exact bounding box coordinates).*

---

## 3. Color Palette System

The color system directly unifies the presentation deck with the C++ CoreSim cairo diagram engine (`generate_diagram.py` and `generate_flowchart.py`):

| Role | Color Name | Hex Code | RGB | Semantic Usage in Presentation & Visuals |
|---|---|---|---|---|
| **Primary Accent** | Electric Cyan | `#4bacc6` | `rgb(75, 172, 198)` | Project titles, department tags, active focus accents, Stage 1 (Workload Layer) |
| **Secondary Accent** | Emerald Mint | `#59bfa6` | `rgb(89, 191, 166)` | Positive metrics, Stage 2 (Core Sim Engine), idle core recovery, status badges |
| **Tertiary Accent** | Deep Violet | `#8c73d9` | `rgb(140, 115, 217)` | Stage 3 (Scheduling Policies), SMP multi-core engine tags, algorithm highlights |
| **Warm Accent** | Amber Orange | `#d99959` | `rgb(217, 153, 89)` | Stage 4 (Telemetry & UI), comparison matrix callouts, queue starvation warnings |
| **Slide Background** | Pure White | `#ffffff` | `rgb(255, 255, 255)` | Universal slide canvas background across all 10 slides |
| **Card / Box Fill** | Soft Ice / Slate | `#f8fafc` | `rgb(248, 250, 252)` | Background fill for structured cards, callouts, and flowchart containers |
| **Card Border** | Subtle Border | `#e2e8f0` | `rgb(226, 232, 240)` | 1-2px border for grouping text containers or diagram framing |
| **Text Primary (Dark)**| Charcoal Text | `#111827` | `rgb(17, 24, 39)` | Main slide titles, universal headers, primary bullet text, high contrast labels |
| **Text Secondary** | Slate Gray | `#4a5568` | `rgb(74, 85, 104)` | Secondary explanations, sub-bullets, author metadata |
| **Text Muted** | Neutral Gray | `#718096` | `rgb(113, 128, 150)` | Footnotes, citations, guide labels, academic department sub-tags |

---

## 4. Typography Hierarchy & Scale

- **Universal Typeface**: Clean Neo-Grotesque Sans-Serif (`Canva Sans` / `DejaVu Sans` / `Open Sans` / `Roboto`).

| Style Role | Font Size (`fontSize`) | Weight (`fontWeight`) | Color (`color`) | Line Height (`lineHeight`) | Alignment (`textAlign`) |
|---|---|---|---|---|---|
| **Deck Main Title (Slide 1)** | `48px` | `bold` | `#111827` | `1.2` | `center` |
| **Institution Name (Slide 1)** | `34px` | `bold` | `#111827` | `1.2` | `center` |
| **Department Tag (Slide 1)** | `24px` | `bold` | `#4bacc6` | `1.2` | `center` |
| **Slide Header (H1, Slides 2–10)**| `48px` | `bold` | `#111827` | `1.2` | `center` |
| **Section Subheading (H2)** | `26px` - `28px` | `bold` | `#4bacc6` | `1.3` | `start` |
| **Primary Lead Keywords** | `22px` - `24px` | `bold` | `#111827` | `1.35` | `start` |
| **Body Text / Bullets (Standard)**| `22px` - `24px` | `normal` | `#111827` / `#2d3748` | `1.35` - `1.4` | `start` |
| **Body Text (Dense Slides 3, 5, 8)**| `20px` - `21px` | `normal` | `#111827` / `#2d3748` | `1.3` - `1.35` | `start` |
| **References / Citations (Slide 10)**| `21px` | `normal` | `#111827` / `#2d3748` | `1.4` | `start` |
| **Metadata / Presenter / Guide** | `18px` - `20px` | `normal` | `#4a5568` / `#718096` | `1.3` | `start` |

---

## 5. Standard Slide Layout Components

### 5.1 Layout Type A: Full-Width Standard Content (Slides 2, 3, 4, 7, 8, 9, 10)
- **Content Bounding Box**:
  - `left`: `120px`
  - `top`: `165px`
  - `width`: `1680px`
  - `height`: `830px`
- **Boundary Guarantees**:
  - Right boundary: `120 + 1680 = 1800px` (Leaves 120px right margin, well within safe zone 1820px).
  - Bottom boundary: `165 + 830 = 995px` (Leaves 85px bottom margin, well within safe zone 1020px).
- **Styling Rules**:
  - Section subheadings (e.g. "Problem Statement:", "Objectives:") use `26px` bold in Electric Cyan `#4bacc6`.
  - Body text uses `21px` - `24px` normal weight in Charcoal `#111827` or Slate `#2d3748`.
  - Lead-in terms are bolded; descriptions are regular weight.
  - Full-block bolding (`fontWeight: "bold"` applied to entire paragraphs) is strictly prohibited.

### 5.2 Layout Type B: 2-Column Split (Slide 5 — Methodology & Flowchart)
- **Left Column (Text Content)**:
  - `left`: `100px`
  - `top`: `165px`
  - `width`: `880px`
  - `height`: `830px`
  - Font size: `20px` - `21px`, normal weight, line-height `1.35`.
  - Bottom boundary: `165 + 830 = 995px` (85px bottom margin).
- **Right Column (Flowchart Diagram)**:
  - Source file: `work_stealing_flowchart.png` (Native resolution: `780 x 700 px`, Aspect Ratio: `1.114`).
  - `left`: `1040px`
  - `top`: `180px`
  - `width`: `780px`
  - `height`: `700px`
  - Gap between columns: `1040 - (100 + 880) = 60px`.
  - Boundary: Right edge `1040 + 780 = 1820px` (exactly on safe margin), Bottom edge `180 + 700 = 880px` (Leaves 200px bottom margin).
  - Preserves exact native resolution without stretching or distortion.

### 5.3 Layout Type C: Full-Width Architecture Diagram (Slide 6)
- **Header Element**: Universal Header Box (`left: 100px, top: 50px, width: 1720px, height: 75px`).
- **Diagram Image Element**:
  - Source file: `architecture_diagram.png` (Native resolution: `1600 x 900 px`, Aspect Ratio: `16:9` / `1.7778`).
  - `left`: `200px`
  - `top`: `165px`
  - `width`: `1520px`
  - `height`: `855px`
- **Boundary Guarantees**:
  - Aspect ratio: `1520 / 855 = 1.7778` (Preserves exact 16:9 aspect ratio without vertical distortion).
  - Right edge: `200 + 1520 = 1720px` (Leaves 200px symmetric left and right margins).
  - Top spacing: `165 - (50 + 75) = 40px` vertical clearance beneath the universal header (eliminating previous 9px collision).
  - Bottom edge: `165 + 855 = 1020px` (Leaves 60px bottom margin, precisely at the safe limit).

### 5.4 Layout Type D: Title Slide (Slide 1)
Refactors and aligns all title slide elements, eliminating overflowing decorative shapes and negative coordinates:
- **Institution Header**: `top: 60px, left: 100px, width: 1720px, height: 45px, fontSize: 34px, fontWeight: "bold", color: "#111827", textAlign: "center"`
- **Department Tag**: `top: 110px, left: 100px, width: 1720px, height: 40px, fontSize: 24px, fontWeight: "bold", color: "#4bacc6", textAlign: "center"`
- **Assessment Sub-tag**: `top: 155px, left: 100px, width: 1720px, height: 35px, fontSize: 20px, fontWeight: "normal", color: "#718096", textAlign: "center"`
- **Project Main Title**: `top: 260px, left: 160px, width: 1600px, height: 75px, fontSize: 48px, fontWeight: "bold", color: "#111827", textAlign: "center"`
- **Project Tagline**: `top: 345px, left: 160px, width: 1600px, height: 40px, fontSize: 24px, fontWeight: "bold", color: "#4bacc6", textAlign: "center"`
- **Presenter Column (Left)**: `top: 450px, left: 180px, width: 620px, height: 320px`
  - Section heading: "Presented By" (`24px` bold, `#111827`)
  - Student names & roll numbers (`20px` normal, `#4a5568`)
- **Guide Column (Right)**: `top: 450px, left: 1120px, width: 620px, height: 320px`
  - Section heading: "Under the Guidance of" (`24px` bold, `#111827`)
  - Faculty guide name & designation (`20px` normal, `#4a5568`)
- **College / Institutional Logo**:
  - Element coordinates: `top: 840px, left: 810px, width: 300px, height: 135px`
  - Horizontally centered: `810 + (300 / 2) = 960px` (Exact canvas midpoint)
  - Bottom edge: `840 + 135 = 975px` (Leaves 105px bottom margin).
- **Decorative Clean-up**:
  - Remove / re-bound rotated line (`locator_id: ...-LB5mHCnxSllM3WNN`) that extended to `X = 2151.4px`.
  - Fix background rectangle (`locator_id: ...-LBRP9LB5JBrMmN9Y`) by resetting `top` from `-4.9px` to `0px`.
  - Optional bottom accent bar: `top: 1010px, left: 100px, width: 1720px, height: 4px, fill: "#4bacc6"`.

---

## 6. Bullet & List Formatting Rules

1. **Zero Double Bullets Guarantee**:
   - Double bullets (`• •`) occur when text strings containing a literal bullet character (`• `) are combined with Canva's native list formatting (`listLevel: 1, listMarker: "disc"`).
   - Strict rule:
     - Either use Canva's native list properties without leading literal bullets in the text string:
       `"First-Come First-Served (FCFS): ..."`
     - Or use standard text mode (`listLevel: 0, listMarker: "none"`) with explicit unicode bullets:
       `"• First-Come First-Served (FCFS): ..."`
     - Under no circumstances may both be applied simultaneously.
2. **Structured Lead-in Bolding**:
   - Every bullet item must begin with a bold keyphrase or concept name followed by a colon or em-dash, with descriptive details in regular font weight:
     - Correct: `• **FCFS:** Non-preemptive scheduling where processes execute in strict arrival order.`
     - Incorrect (all bold): `• **FCFS: Non-preemptive scheduling where processes execute in strict arrival order.**`
3. **Item Spacing and Line-Height**:
   - Distinct bullet items should be separated by a single blank line or an explicit paragraph break (`\n\n`).
   - Line height multiplier must remain between `1.30` and `1.40` for readability and compact vertical packing.

---

## 7. Slide-by-Slide Text Condensation & Layout Guidance (Slides 1–10)

To guarantee zero overflow (`Y + height <= 1020px`) across all slides while preserving complete technical rigor:

### Slide 1: Title Slide
- **Layout**: Type D (Title Slide).
- **Content**:
  - Header: Department of Computer Science & Engineering
  - Tag: Capstone Project Evaluation / Operating Systems Laboratory
  - Title: CoreSim: CPU Scheduling Simulator
  - Tagline: A Modular C++17 Multi-Core Simulator with Real-Time ASCII Telemetry
  - Presenters: Student team member names and enrollment IDs.
  - Guide: Faculty advisor name and departmental title.
  - Logo: Centered at `X = 810, top = 840, w = 300, h = 135`.

### Slide 2: Motivation & Background
- **Layout**: Type A (Full-Width Standard Content).
- **Header Element**: "Motivation & Background" (`top: 50, left: 100, w: 1720, h: 75`).
- **Body Bounding Box**: `top: 165, left: 120, w: 1680, h: 830`.
- **Approved Condensed Content** (`fontSize: 24px`, normal weight, bold lead-ins):
  - **Central Pillar of OS:** CPU scheduling dictates processor utilization, turnaround latency, and multiprogramming throughput across modern operating systems.
  - **The Visualization Gap:** Dynamic queue reordering, mid-burst preemption, and core starvation cannot be understood from static equations alone.
  - **Symmetric Multiprocessing (SMP):** Modern multi-core computing requires contrasting centralized Global Queues with distributed Per-Core Queues.
  - **Real-Time Visual Telemetry:** CoreSim provides a zero-dependency C++17 engine producing immediate ASCII Gantt charts and comparative metrics.

### Slide 3: Literature Survey
- **Layout**: Type A (Full-Width Standard Content).
- **Header Element**: "Literature Survey" (`top: 50, left: 100, w: 1720, h: 75`).
- **Body Bounding Box**: `top: 165, left: 120, w: 1680, h: 830`.
- **Approved Condensed Content** (`fontSize: 21px`, eliminates prior 187.6px bottom overflow):
  - **Classical Batch Models (Silberschatz et al.):** FCFS and SJF establish baseline queuing theory; FCFS suffers severe average latency due to the Convoy Effect.
  - **Time-Sliced Interactive Models:** Round Robin (RR) and Priority scheduling ensure responsiveness; tuning time quantum ($Q$) balances latency against context-switching overhead.
  - **Production Kernel Schedulers:** Linux O(1) and CFS utilize complex red-black trees, making academic inspection and dynamic tracing opaque.
  - **Existing Educational Simulators:** Predominantly web/Java-based tools modeling single-core FIFO/RR, requiring heavy runtimes and lacking multi-core SMP dynamics.
  - **CoreSim Proposed Solution:** A zero-dependency C++17 modular simulator combining 6 classic single-core policies with SMP work-stealing and real-time ASCII telemetry.

### Slide 4: Problem Statement and Objectives
- **Layout**: Type A (Full-Width Standard Content).
- **Header Element**: "Problem Statement and Objectives" (`top: 50, left: 100, w: 1720, h: 75`).
- **Body Bounding Box**: `top: 165, left: 120, w: 1680, h: 830`.
- **Approved Structured Content** (Eliminates prior 100% bolding defect):
  - **Problem Statement** (`fontSize: 26px, bold, color: #4bacc6`):
    - Design and engineer an interactive, zero-dependency terminal CPU scheduling simulator modeling single-core and multi-core SMP architectures with real-time ASCII Gantt charts and performance telemetry.
  - **Core Objectives** (`fontSize: 26px, bold, color: #4bacc6`):
    - **6 Classic Single-Core Schedulers:** Implement FCFS, SJF (NP), SRTF (P), Priority (NP & P), and Round Robin (configurable $Q$).
    - **Multi-Core SMP Simulation:** Support 2 to 16 cores contrasting Global Shared Queue against Distributed Per-Core Queues with dynamic Work Stealing.
    - **Continuous Gantt Timeline:** Automatically merge consecutive execution slices and detect CPU IDLE gaps with exact time markers.
    - **Telemetry & Benchmarking:** Compute Turnaround (TAT), Waiting (WT), Response Times (RT), and Makespan across an automated comparison matrix.

### Slide 5: Proposed Methodology
- **Layout**: Type B (2-Column Split).
- **Header Element**: "Proposed Methodology" (`top: 50, left: 100, w: 1720, h: 75`).
- **Left Column** (`top: 165, left: 100, w: 880, h: 830`):
  - **Approved Condensed Content** (`fontSize: 20px - 21px`, eliminates prior 401.8px bottom overflow):
    - **1. Workload Ingestion:**
      - 5 built-in presets (Classic Balanced, Convoy Effect, Preemption Edge, Multi-Core 8-Task, Simultaneous Arrivals).
      - Interactive manual process entry (PID, Arrival, Burst, Priority) and uniform pseudo-random workload generator.
    - **2. Discrete Event Time-Stepped Simulation:**
      - Clock engine ($t = 0, 1, 2...$) tracking dynamic arrivals.
      - Queue re-evaluation and preemption checks executed at every 1-unit time tick.
    - **3. Multi-Core SMP Queuing Models:**
      - **Global Shared Queue:** Centralized thread-safe FIFO/priority queue pulled by idle cores.
      - **Distributed Per-Core Queues:** Independent queues with dynamic Work Stealing from victim core tail.
    - **4. Performance Telemetry Engine:**
      - Turnaround Time: $TAT = CT - AT$
      - Waiting Time: $WT = TAT - BT$
      - Response Time: $RT = Start - AT$
- **Right Column** (`top: 180, left: 1040, w: 780, h: 700`):
  - Element holds `work_stealing_flowchart.png` in native 780x700 aspect ratio with 200px bottom breathing room.

### Slide 6: System Design – Architecture Diagram
- **Layout**: Type C (Full-Width Diagram).
- **Header Element**: "System Design – Architecture Diagram" (`top: 50, left: 100, w: 1720, h: 75`).
- **Diagram Image Element**: `top: 165, left: 200, w: 1520, h: 855`.
- **Content**:
  - Embeds `architecture_diagram.png` preserving native 16:9 ratio.
  - Depicts 4 semantic architectural layers:
    1. Workload Layer (`#4bacc6` - Presets, Manual Entry, Random Generator)
    2. Core Simulation Engine (`#59bfa6` - Event Loop, Clock, Dispatcher)
    3. Scheduling Policies (`#8c73d9` - 6 Single-Core Algorithms + Multi-Core Global/Per-Core)
    4. Telemetry & Terminal UI (`#d99959` - ASCII Gantt, Comparison Matrix, Performance Metrics)
  - Leaves 40px vertical clearance below the header and 60px bottom margin.

### Slide 7: Tech Stack / Tools Used
- **Layout**: Type A (Full-Width Standard Content).
- **Header Element**: "Tech Stack / Tools Used" (`top: 50, left: 100, w: 1720, h: 75`).
- **Body Bounding Box**: `top: 165, left: 120, w: 1680, h: 830`.
- **Approved Condensed Content** (`fontSize: 22px`, eliminates prior 117.9px overflow and 0px right margin):
  - **Programming Language & Standard:** Modern C++17 (`std::vector`, `std::deque`, structured bindings, lambdas).
  - **Modular Architecture:** Header-only design organized into 3 logical layers (`core/`, `schedulers/`, `ui/`); every source file strictly under 95 lines.
  - **Compiler & Build System:** Direct GNU C++ Compiler (`g++ -std=c++17 main.cpp -o coresim`) — zero external dependencies, no complex build tools needed.
  - **Queuing & State Primitives:** Standard priority queues, double-ended queues (`std::deque`), dynamic Gantt timeline blocks (`vector<GanttBlock>`).
  - **Terminal Visualization:** ANSI box-drawing ASCII characters with auto-wrapping for multi-core Gantt charts.
  - **Platform Portability:** Native cross-platform execution on Linux, macOS, and POSIX terminal environments.

### Slide 8: Implementation
- **Layout**: Type A (Full-Width Standard Content).
- **Header Element**: "Implementation" (`top: 50, left: 100, w: 1720, h: 75`).
- **Body Bounding Box**: `top: 165, left: 120, w: 1680, h: 830`.
- **Approved Condensed Content** (`fontSize: 21px`, eliminates prior 247.9px bottom overflow):
  - **Modular Package Breakdown:**
    - `core/`: Process model (`Process.h`), GanttBlock timeline merger (`GanttBlock.h`), SimulationResult metrics aggregator.
    - `schedulers/`: Standalone headers for FCFS, SJF, SRTF, Priority NP/P, Round Robin, GlobalQueue, and PerCoreQueue.
    - `ui/`: Crash-proof InputUtils, ASCII GanttRenderer, TablePrinter, Workload generator, and Menu controller.
  - **Continuous Gantt Block Merging:** Seamlessly combines consecutive 1-unit execution ticks of the same process into unified Gantt segments.
  - **Preemptive Context Simulation:** Accurately pauses running processes upon higher-priority or shorter-job arrivals without state corruption.
  - **Dynamic Work Stealing:** Starving cores automatically inspect peer queues and migrate back-most tasks to balance multi-core workloads.
  - **Side-by-Side Comparison Matrix:** Executes all algorithms consecutively on identical workloads to display metric divergence.

### Slide 9: Conclusion and Future Scope
- **Layout**: Type A (Full-Width Standard Content).
- **Header Element**: "Conclusion and Future Scope" (`top: 50, left: 100, w: 1720, h: 75`).
- **Body Bounding Box**: `top: 165, left: 120, w: 1680, h: 830`.
- **Approved Structured Content** (`fontSize: 21px - 22px`, normal body weight, eliminates prior 121.5px overflow and 100% bolding):
  - **Conclusion** (`fontSize: 26px, bold, color: #4bacc6`):
    - **CoreSim:** Successfully demonstrates practical trade-offs of CPU scheduling in single and multi-core SMP environments.
    - **Empirical Validation:** SRTF achieves minimal average waiting times; Round Robin delivers optimal response latency for interactive workloads.
    - **SMP Scalability:** Distributed queues with work-stealing achieve superior scalability over centralized queues by eliminating single-queue lock contention.
  - **Future Scope** (`fontSize: 26px, bold, color: #4bacc6`):
    - **Multi-Level Feedback Queue (MLFQ):** Dynamic priority aging based on historical CPU burst and I/O wait times.
    - **NUMA & Cache Affinity:** Modeling cache warmth and non-uniform memory access latencies across processor nodes.
    - **Real-Time Scheduling:** Extending the engine to support Earliest Deadline First (EDF) and Rate Monotonic Scheduling (RMS).

### Slide 10: References
- **Layout**: Type A (Full-Width Standard Content).
- **Header Element**: "References" (`top: 50, left: 100, w: 1720, h: 75`).
- **Body Bounding Box**: `top: 220, left: 160, w: 1600, h: 750`.
- **Approved Content** (`fontSize: 21px`, normal weight, line-height `1.4`):
  1. Silberschatz, A., Galvin, P. B., & Gagne, G. — *Operating System Concepts* (10th Edition), John Wiley & Sons.
  2. Tanenbaum, A. S., & Bos, H. — *Modern Operating Systems* (4th Edition), Pearson.
  3. Love, R. — *Linux Kernel Development* (3rd Edition, Chapter 4: Process Scheduling), Addison-Wesley.
  4. Blumofe, R. D., & Leiserson, C. E. — *Scheduling Multithreaded Computations by Work Stealing*, Journal of the ACM.
  5. Stroustrup, B. — *The C++ Programming Language* (4th Edition), Addison-Wesley.

---

## 8. Verification Method & Programmatic Inspection Commands

### 8.1 Geometric Verification Formulas
Every element $E$ on slide $P$ must satisfy the following geometric invariants:

$$\text{left} \ge 0$$
$$\text{top} \ge 0$$
$$\text{left} + \text{width} \le 1920$$
$$\text{top} + \text{height} \le 1080$$

For safe margin compliance, all text and interactive content elements must additionally satisfy:

$$\text{left} \ge 100$$
$$\text{left} + \text{width} \le 1820$$
$$\text{top} \ge 50$$
$$\text{top} + \text{height} \le 1020$$

### 8.2 Header Centering Invariant
For every header on Slides 2 through 10:

$$X_{\text{center}} = \text{left} + \frac{\text{width}}{2} = 100 + \frac{1720}{2} = 960\text{px}$$

### 8.3 Automated Programmatic Verification Script
To verify Canva design dump JSON (`design_dump.json`) against these invariants:

```bash
python3 -c "
import json, sys

with open('design_dump.json') as f:
    data = json.load(f)

pages = data.get('design_content', {}).get('pages', [])
print(f'Total pages found: {len(pages)}')
assert len(pages) == 10, f'Expected 10 pages, found {len(pages)}'

overflow_errors = []
header_errors = []

for idx, page in enumerate(pages):
    p_num = idx + 1
    elements = page.get('elements', [])
    for el in elements:
        loc = el.get('locator_id', 'unknown')
        l = el.get('left', 0)
        t = el.get('top', 0)
        w = el.get('width', 0)
        h = el.get('height', 0)
        
        # Hard canvas boundaries
        if l < 0 or t < 0 or (l + w) > 1920 or (t + h) > 1080:
            overflow_errors.append(f'Slide {p_num} Element {loc}: Canvas overflow (t={t}, l={l}, w={w}, h={h})')
        
        # Safe margin warning for content boxes
        if (t + h) > 1020 and el.get('type') == 'text':
            overflow_errors.append(f'Slide {p_num} Text {loc}: Exceeds safe bottom margin 1020px (bottom={t+h})')
            
        # Universal header check for Slides 2-10
        if p_num >= 2 and el.get('type') == 'text' and t == 50 and l == 100:
            center_x = l + (w / 2)
            if abs(center_x - 960) > 1.0:
                header_errors.append(f'Slide {p_num} Header center is {center_x}, expected 960.0')

if overflow_errors:
    print('OVERFLOW CHECKS FAILED:')
    for err in overflow_errors:
        print('  -', err)
    sys.exit(1)
else:
    print('OVERFLOW CHECKS PASSED: Zero overflows detected across all 10 slides.')

if header_errors:
    print('HEADER CENTERING CHECKS FAILED:')
    for err in header_errors:
        print('  -', err)
    sys.exit(1)
else:
    print('HEADER CENTERING CHECKS PASSED: Universal headers properly centered at X=960px.')
"
```

### 8.4 Visual & Stylistic Checklist
Before releasing slides to stakeholders:
1. **Slide 1**: No elements extend beyond $X=1920$ or $Y < 0$. Logo centered at $X=960$.
2. **Slide 2**: Dedicated header present at `top: 50, left: 100, width: 1720, height: 75`.
3. **Slides 3, 7, 8**: Zero double-bullet symbols (`• •`).
4. **Slide 4 & 9**: No 100% bold text blocks; headings are colored `#4bacc6` with normal weight body descriptions.
5. **Slide 5**: Flowchart preserved at `780 x 700 px` without cropping or overlapping text.
6. **Slide 6**: Architecture diagram preserves `16:9` widescreen ratio with 40px vertical clearance under the header.
7. **Slide 10**: Standardized left margin at `160px` with uniform citation font size `21px`.
