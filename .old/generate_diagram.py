import cairo

# Setup 1600x900 surface for crisp presentation slide placement
width, height = 1600, 900
surface = cairo.ImageSurface(cairo.FORMAT_ARGB32, width, height)
ctx = cairo.Context(surface)

# Background - Modern subtle gradient / dark clean palette
ctx.rectangle(0, 0, width, height)
pat = cairo.LinearGradient(0, 0, width, height)
pat.add_color_stop_rgb(0, 0.05, 0.08, 0.12)
pat.add_color_stop_rgb(1, 0.09, 0.13, 0.18)
ctx.set_source(pat)
ctx.fill()

# Helper for rounded rectangles
def draw_rounded_rect(ctx, x, y, w, h, r, fill_col, stroke_col=None, stroke_width=2):
    ctx.new_sub_path()
    ctx.arc(x + w - r, y + r, r, -1.570796, 0)
    ctx.arc(x + w - r, y + h - r, r, 0, 1.570796)
    ctx.arc(x + r, y + h - r, r, 1.570796, 3.14159)
    ctx.arc(x + r, y + r, r, 3.14159, 4.71239)
    ctx.close_path()
    if fill_col:
        ctx.set_source_rgba(*fill_col)
        ctx.fill_preserve()
    if stroke_col:
        ctx.set_source_rgba(*stroke_col)
        ctx.set_line_width(stroke_width)
        ctx.stroke()
    else:
        ctx.new_path()

# Title banner inside diagram
ctx.select_font_face("DejaVu Sans", cairo.FONT_SLANT_NORMAL, cairo.FONT_WEIGHT_BOLD)
ctx.set_font_size(32)
ctx.set_source_rgb(0.29, 0.67, 0.78) # #4bacc6 cyan
ctx.move_to(60, 60)
ctx.show_text("CoreSim: Modular CPU Scheduling & SMP Architecture")

ctx.select_font_face("DejaVu Sans", cairo.FONT_SLANT_NORMAL, cairo.FONT_WEIGHT_NORMAL)
ctx.set_font_size(16)
ctx.set_source_rgb(0.7, 0.78, 0.85)
ctx.move_to(60, 90)
ctx.show_text("End-to-End System Flow: From Workload Ingestion to Multi-Core Dispatching & ASCII Telemetry")

# 4 Major Architectural Columns / Stages
# Stage 1: Workload Intake (x=60, w=330)
# Stage 2: Core Simulation Engine (x=430, w=340)
# Stage 3: Scheduler Policies (x=810, w=380)
# Stage 4: Telemetry & Visualization (x=1230, w=310)

stages = [
    (60, 130, 330, 710, "1. WORKLOAD LAYER", (0.12, 0.18, 0.25, 0.95), (0.29, 0.67, 0.78, 0.8)),
    (430, 130, 340, 710, "2. CORE SIM ENGINE", (0.12, 0.18, 0.25, 0.95), (0.35, 0.75, 0.65, 0.8)),
    (810, 130, 380, 710, "3. SCHEDULING POLICIES", (0.12, 0.18, 0.25, 0.95), (0.55, 0.45, 0.85, 0.8)),
    (1230, 130, 310, 710, "4. TELEMETRY & UI", (0.12, 0.18, 0.25, 0.95), (0.85, 0.60, 0.35, 0.8)),
]

for x, y, w, h, title, fill, stroke in stages:
    draw_rounded_rect(ctx, x, y, w, h, 14, fill, stroke, 2)
    # Stage Title Box
    draw_rounded_rect(ctx, x, y, w, 48, 14, (stroke[0]*0.4, stroke[1]*0.4, stroke[2]*0.4, 0.95), stroke, 1.5)
    ctx.select_font_face("DejaVu Sans", cairo.FONT_SLANT_NORMAL, cairo.FONT_WEIGHT_BOLD)
    ctx.set_font_size(16)
    ctx.set_source_rgb(1, 1, 1)
    ctx.move_to(x + 20, y + 31)
    ctx.show_text(title)

# Draw internal sub-boxes
# --- STAGE 1: Workload ---
w_items = [
    ("Preset Benchmarks (1-5)", "• Preset 1: Classic Balanced\n• Preset 2: Convoy Showcase\n• Preset 3: Preemption Edge\n• Preset 4: 8-Proc Multi-Core\n• Preset 5: Simultaneous (t=0)"),
    ("Interactive Manual Input", "• Custom Process IDs\n• Arbitrary Arrival Times\n• CPU Burst Duration\n• Priority Rank Assignment"),
    ("Random Workload Gen", "• Uniform Distribution\n• Bounds: Count, Max Arrival\n• Min/Max Burst Times\n• Dynamic Pseudo-Random")
]
sy = 195
for title, desc in w_items:
    draw_rounded_rect(ctx, 80, sy, 290, 195, 10, (0.08, 0.12, 0.17, 0.9), (0.25, 0.35, 0.45, 0.6), 1)
    ctx.select_font_face("DejaVu Sans", cairo.FONT_SLANT_NORMAL, cairo.FONT_WEIGHT_BOLD)
    ctx.set_font_size(14)
    ctx.set_source_rgb(0.29, 0.67, 0.78)
    ctx.move_to(95, sy + 28)
    ctx.show_text(title)
    ctx.select_font_face("DejaVu Sans", cairo.FONT_SLANT_NORMAL, cairo.FONT_WEIGHT_NORMAL)
    ctx.set_font_size(12)
    ctx.set_source_rgb(0.8, 0.85, 0.9)
    ly = sy + 55
    for line in desc.split("\n"):
        ctx.move_to(95, ly)
        ctx.show_text(line)
        ly += 25
    sy += 215

# --- STAGE 2: Core Sim Engine ---
c_items = [
    ("Process Model (Process.h)", "• PID & Execution Lifecycle\n• Arrival & Burst Metrics\n• Start & Completion (CT)\n• Turnaround (TAT = CT - AT)\n• Waiting (WT = TAT - BT)\n• Response Time (RT = Start - AT)"),
    ("Discrete Event Clock", "• Time-stepped tick loop (t = 0, 1, 2...)\n• Dynamic arrival queue checks\n• Non-blocking state updates"),
    ("Execution Manager", "• Gantt Block Merger (Continuous Slices)\n• Idle CPU detection (IDLE state)\n• Process completion verification")
]
sy = 195
for title, desc in c_items:
    h_box = 210 if "Lifecycle" in desc else 180
    draw_rounded_rect(ctx, 450, sy, 300, h_box, 10, (0.08, 0.12, 0.17, 0.9), (0.35, 0.75, 0.65, 0.6), 1)
    ctx.select_font_face("DejaVu Sans", cairo.FONT_SLANT_NORMAL, cairo.FONT_WEIGHT_BOLD)
    ctx.set_font_size(14)
    ctx.set_source_rgb(0.35, 0.75, 0.65)
    ctx.move_to(465, sy + 28)
    ctx.show_text(title)
    ctx.select_font_face("DejaVu Sans", cairo.FONT_SLANT_NORMAL, cairo.FONT_WEIGHT_NORMAL)
    ctx.set_font_size(12)
    ctx.set_source_rgb(0.8, 0.85, 0.9)
    ly = sy + 55
    for line in desc.split("\n"):
        ctx.move_to(465, ly)
        ctx.show_text(line)
        ly += 24
    sy += h_box + 20

# --- STAGE 3: Scheduling Policies ---
# Box 1: Single Core
draw_rounded_rect(ctx, 830, 195, 340, 310, 10, (0.08, 0.12, 0.17, 0.9), (0.55, 0.45, 0.85, 0.6), 1)
ctx.select_font_face("DejaVu Sans", cairo.FONT_SLANT_NORMAL, cairo.FONT_WEIGHT_BOLD)
ctx.set_font_size(14)
ctx.set_source_rgb(0.7, 0.6, 0.95)
ctx.move_to(845, 223)
ctx.show_text("Single-Core Scheduling Engine")

single_algos = [
    "• FCFS: First-Come First-Served",
    "• SJF: Shortest Job First (Non-Preemptive)",
    "• SRTF: Preemptive Shortest Remaining Time",
    "• Priority (NP): Fixed Priority Execution",
    "• Priority (P): Preemptive Priority Dispatch",
    "• Round Robin: Cyclic Quantum (Q) Time-Slicing"
]
ctx.select_font_face("DejaVu Sans", cairo.FONT_SLANT_NORMAL, cairo.FONT_WEIGHT_NORMAL)
ctx.set_font_size(12)
ctx.set_source_rgb(0.85, 0.85, 0.92)
ly = 255
for a in single_algos:
    ctx.move_to(845, ly)
    ctx.show_text(a)
    ly += 30

# Box 2: Multi-Core SMP
draw_rounded_rect(ctx, 830, 525, 340, 290, 10, (0.08, 0.12, 0.17, 0.9), (0.55, 0.45, 0.85, 0.6), 1)
ctx.select_font_face("DejaVu Sans", cairo.FONT_SLANT_NORMAL, cairo.FONT_WEIGHT_BOLD)
ctx.set_font_size(14)
ctx.set_source_rgb(0.7, 0.6, 0.95)
ctx.move_to(845, 553)
ctx.show_text("Multi-Core SMP Engine (2 - 16 Cores)")

multi_desc = [
    "Architecture A: Global Shared Queue",
    "  - Centralized thread-safe ready queue",
    "  - Any idle core pulls next available task",
    "",
    "Architecture B: Per-Core Work Stealing",
    "  - Distributed independent queues per core",
    "  - Initial greedy least-loaded assignment",
    "  - Dynamic Process Migration (Work Stealing)",
    "    Idle cores steal from back of loaded queues"
]
ctx.select_font_face("DejaVu Sans", cairo.FONT_SLANT_NORMAL, cairo.FONT_WEIGHT_NORMAL)
ctx.set_font_size(11.5)
ctx.set_source_rgb(0.85, 0.85, 0.92)
ly = 582
for line in multi_desc:
    ctx.move_to(845, ly)
    ctx.show_text(line)
    ly += 22

# --- STAGE 4: Telemetry & Visualization ---
t_items = [
    ("ASCII Gantt Charts", "• Single-Core & Multi-Core\n• Stacked Core Timelines\n• Visual IDLE State Display\n• Exact Time Slot Markers\n• Terminal Auto-Wrapping"),
    ("Per-Process Table", "• Detailed PID Breakdown\n• Arrival, Burst, Core ID\n• Start & Completion Times\n• Turnaround & Wait Times"),
    ("Comparison Matrix", "• Side-by-side Benchmarking\n• Average Waiting Time\n• Average Turnaround Time\n• Average Response Time\n• Total Makespan Duration")
]
sy = 195
for title, desc in t_items:
    draw_rounded_rect(ctx, 1250, sy, 270, 195, 10, (0.08, 0.12, 0.17, 0.9), (0.85, 0.60, 0.35, 0.6), 1)
    ctx.select_font_face("DejaVu Sans", cairo.FONT_SLANT_NORMAL, cairo.FONT_WEIGHT_BOLD)
    ctx.set_font_size(14)
    ctx.set_source_rgb(0.95, 0.70, 0.45)
    ctx.move_to(1265, sy + 28)
    ctx.show_text(title)
    ctx.select_font_face("DejaVu Sans", cairo.FONT_SLANT_NORMAL, cairo.FONT_WEIGHT_NORMAL)
    ctx.set_font_size(12)
    ctx.set_source_rgb(0.9, 0.85, 0.8)
    ly = sy + 55
    for line in desc.split("\n"):
        ctx.move_to(1265, ly)
        ctx.show_text(line)
        ly += 25
    sy += 215

# Connective Flow Arrows between stages
def draw_arrow(ctx, x1, y1, x2, y2):
    ctx.set_source_rgba(0.29, 0.67, 0.78, 0.7)
    ctx.set_line_width(3)
    ctx.move_to(x1, y1)
    ctx.line_to(x2, y2)
    ctx.stroke()
    # Arrow head
    ctx.move_to(x2, y2)
    ctx.line_to(x2 - 10, y2 - 6)
    ctx.line_to(x2 - 10, y2 + 6)
    ctx.close_path()
    ctx.fill()

draw_arrow(ctx, 390, 485, 428, 485)
draw_arrow(ctx, 770, 485, 808, 485)
draw_arrow(ctx, 1190, 485, 1228, 485)

# Save high-res PNG
surface.write_to_png("architecture_diagram.png")
print("SUCCESS: architecture_diagram.png generated")
