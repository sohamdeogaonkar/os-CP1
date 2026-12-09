import cairo

width, height = 780, 700
surface = cairo.ImageSurface(cairo.FORMAT_ARGB32, width, height)
ctx = cairo.Context(surface)

# Background - dark rounded card
ctx.rectangle(0, 0, width, height)
ctx.set_source_rgb(0.06, 0.10, 0.15)
ctx.fill()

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

# Card header
draw_rounded_rect(ctx, 20, 20, 740, 50, 8, (0.12, 0.18, 0.25, 0.95), (0.29, 0.67, 0.78, 0.8), 1.5)
ctx.select_font_face("DejaVu Sans", cairo.FONT_SLANT_NORMAL, cairo.FONT_WEIGHT_BOLD)
ctx.set_font_size(18)
ctx.set_source_rgb(0.29, 0.67, 0.78)
ctx.move_to(40, 52)
ctx.show_text("Multi-Core Work Stealing & Process Migration")

# Core 0 Queue (Overloaded)
draw_rounded_rect(ctx, 40, 95, 330, 260, 10, (0.10, 0.14, 0.20, 0.95), (0.85, 0.45, 0.45, 0.8), 2)
ctx.set_source_rgb(0.95, 0.55, 0.55)
ctx.move_to(60, 128)
ctx.show_text("Core 0 (Overloaded Core)")
ctx.select_font_face("DejaVu Sans", cairo.FONT_SLANT_NORMAL, cairo.FONT_WEIGHT_NORMAL)
ctx.set_font_size(13)
ctx.set_source_rgb(0.7, 0.75, 0.8)
ctx.move_to(60, 155)
ctx.show_text("Running: Process P1 (Burst: 12)")

# Ready queue blocks
draw_rounded_rect(ctx, 60, 175, 75, 45, 6, (0.2, 0.35, 0.5, 0.9), (0.3, 0.5, 0.7, 1), 1)
ctx.set_source_rgb(1, 1, 1)
ctx.move_to(80, 203); ctx.show_text("P3 (8)")

draw_rounded_rect(ctx, 145, 175, 75, 45, 6, (0.2, 0.35, 0.5, 0.9), (0.3, 0.5, 0.7, 1), 1)
ctx.move_to(165, 203); ctx.show_text("P4 (6)")

draw_rounded_rect(ctx, 230, 175, 75, 45, 6, (0.6, 0.3, 0.2, 0.9), (0.9, 0.45, 0.3, 1), 2)
ctx.set_source_rgb(1, 0.9, 0.9)
ctx.move_to(242, 203); ctx.show_text("P7 (10)*")

ctx.select_font_face("DejaVu Sans", cairo.FONT_SLANT_ITALIC, cairo.FONT_WEIGHT_NORMAL)
ctx.set_font_size(12)
ctx.set_source_rgb(0.9, 0.6, 0.4)
ctx.move_to(60, 255)
ctx.show_text("* P7 is at tail of queue (Target for stealing)")
ctx.move_to(60, 285)
ctx.set_source_rgb(0.65, 0.7, 0.75)
ctx.show_text("Queue Backlog Load: 24 units")

# Core 1 Queue (Idle / Starving)
draw_rounded_rect(ctx, 410, 95, 330, 260, 10, (0.10, 0.14, 0.20, 0.95), (0.35, 0.75, 0.65, 0.8), 2)
ctx.select_font_face("DejaVu Sans", cairo.FONT_SLANT_NORMAL, cairo.FONT_WEIGHT_BOLD)
ctx.set_font_size(16)
ctx.set_source_rgb(0.35, 0.75, 0.65)
ctx.move_to(430, 128)
ctx.show_text("Core 1 (Idle / Starving)")
ctx.select_font_face("DejaVu Sans", cairo.FONT_SLANT_NORMAL, cairo.FONT_WEIGHT_NORMAL)
ctx.set_font_size(13)
ctx.set_source_rgb(0.7, 0.75, 0.8)
ctx.move_to(430, 155)
ctx.show_text("Running: None (IDLE)")

draw_rounded_rect(ctx, 430, 175, 290, 45, 6, (0.15, 0.2, 0.25, 0.5), (0.3, 0.4, 0.45, 0.5), 1)
ctx.set_source_rgb(0.6, 0.65, 0.7)
ctx.move_to(510, 203)
ctx.show_text("[ Local Queue Empty ]")

ctx.select_font_face("DejaVu Sans", cairo.FONT_SLANT_NORMAL, cairo.FONT_WEIGHT_BOLD)
ctx.set_font_size(13)
ctx.set_source_rgb(0.35, 0.75, 0.65)
ctx.move_to(430, 255)
ctx.show_text("Action: Initiates Dynamic Steal")
ctx.select_font_face("DejaVu Sans", cairo.FONT_SLANT_NORMAL, cairo.FONT_WEIGHT_NORMAL)
ctx.set_font_size(12)
ctx.set_source_rgb(0.65, 0.7, 0.75)
ctx.move_to(430, 285)
ctx.show_text("Scans for core with max queue size")

# Curved Migration Arrow from Core 0 to Core 1
ctx.set_source_rgba(0.29, 0.67, 0.78, 0.9)
ctx.set_line_width(3)
ctx.move_to(270, 225)
ctx.curve_to(310, 320, 470, 320, 520, 230)
ctx.stroke()
# Arrowhead
ctx.move_to(520, 230)
ctx.line_to(510, 245)
ctx.line_to(530, 242)
ctx.close_path()
ctx.fill()

ctx.select_font_face("DejaVu Sans", cairo.FONT_SLANT_NORMAL, cairo.FONT_WEIGHT_BOLD)
ctx.set_font_size(13)
ctx.set_source_rgb(0.29, 0.67, 0.78)
ctx.move_to(315, 345)
ctx.show_text("P7 Migrated (Work Steal)")

# Step by Step Protocol Box
draw_rounded_rect(ctx, 40, 380, 700, 290, 10, (0.08, 0.12, 0.17, 0.95), (0.25, 0.35, 0.45, 0.8), 1.5)
ctx.select_font_face("DejaVu Sans", cairo.FONT_SLANT_NORMAL, cairo.FONT_WEIGHT_BOLD)
ctx.set_font_size(15)
ctx.set_source_rgb(0.95, 0.70, 0.45)
ctx.move_to(60, 412)
ctx.show_text("Work Stealing Algorithm Flow (PerCoreQueue.h)")

steps = [
    "1. Periodic Starvation Check: Core checks if running == -1 && local.empty().",
    "2. Victim Core Identification: Locates core with maximum pending backlog.",
    "3. Tail Dequeue: Stolen process is popped from BACK of victim's queue (LIFO).",
    "4. Cache Locality Benefit: Victim retains warm cache for HEAD of queue tasks.",
    "5. Dynamic Load Rebalancing: Core balances load without centralized lock contention.",
    "6. Automatic CPU Utilization: Prevents core idling when jobs are waiting."
]
ctx.select_font_face("DejaVu Sans", cairo.FONT_SLANT_NORMAL, cairo.FONT_WEIGHT_NORMAL)
ctx.set_font_size(12.5)
ctx.set_source_rgb(0.85, 0.88, 0.92)
ly = 445
for s in steps:
    ctx.move_to(60, ly)
    ctx.show_text(s)
    ly += 37

surface.write_to_png("work_stealing_flowchart.png")
print("SUCCESS: work_stealing_flowchart.png generated")
