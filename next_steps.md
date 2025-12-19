# Next Steps Roadmap – Aquarium ECS Project

This document tells you **exactly what to work on next**, in the correct order, and what to *avoid* so you don’t over-engineer.

---

## Phase 1 – Freeze the Engine (DO THIS FIRST)

**Goal:** Stop touching ECS, scheduler, command buffer, events, assets.

### Rules
- No refactors to ECS internals
- No new engine abstractions
- Treat the engine as if it were a third‑party library

✅ You are *done* with engine work for now.

---

## Phase 2 – Build One Complete Gameplay Loop

**Goal:** Create a full “buy → simulate → reward → repeat” loop.

### Tasks
- Fish generate coins over time
- Coin rate is visible to the player
- Buying fish increases income *and* pressure

### Example
- Each fish earns +1 coin every 3 seconds
- Too many fish slightly reduce efficiency

This creates **decision-making**, not just clicking.

---

## Phase 3 – Fish Behavior Variety

**Goal:** Make fish feel different, not just more.

### Add at least TWO of these
- Faster fish (higher speed, higher cost)
- Slow fish (cheap, low income)
- Schooling strength differences
- Different wandering ranges

### Rule
If two fish feel the same, remove one.

---

## Phase 4 – Constraints & Progression

**Goal:** Prevent infinite linear growth.

### Simple constraints
- Tank capacity (soft cap)
- Food cost or upkeep
- Pollution / happiness meter

Constraints create strategy.

---

## Phase 5 – UX & Feel (High Impact)

**Goal:** Make the game feel alive.

### Easy wins
- Smooth fish turning
- Subtle idle motion
- Button hover feedback
- Coin counter animation

Polish beats features.

---

## Phase 6 – Light Data-Driven Tuning (Optional)

**Only do this AFTER gameplay feels good.**

### Move to config
- Fish speed
- Fish cost
- Income rate

Do **not** make everything data-driven yet.

---

## What NOT To Do (Yet)

Avoid these entirely for now:
- Multithreading
- Editors
- Full JSON entity definitions
- Scripting languages
- Networking
- Engine rewrites

These kill momentum.

---

## Weekly Execution Plan

### Week 1
- Implement coin generation system
- Add 1–2 fish behavior variations
- Improve movement feel

### Week 2
- Add progression constraint
- Improve UI feedback
- Balance pacing

At the end of Week 2, you should have:
- A real game
- A fun core loop
- Confidence to keep going

---

## Final Rule

> Build gameplay until the engine *forces* you to change it.

You are on the right path.