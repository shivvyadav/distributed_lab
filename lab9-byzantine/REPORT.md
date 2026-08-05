# Lab 9 — Byzantine Generals Problem

## 1. Title
Implementation of Byzantine Generals Agreement (Oral Messages)

## 2. Objective
To simulate the Byzantine generals problem and observe how loyal processes reach agreement using majority voting.

## 3. Theory
The Byzantine generals problem deals with agreement when some processes may behave maliciously and send conflicting messages. Loyal processes must still agree on the same action. With oral messages, processes exchange values and decide by majority.

### 3.1 Commander and lieutenants
One process acts as commander and sends an order such as ATTACK or RETREAT. The other processes are lieutenants that must follow a common decision.

### 3.2 Traitor behavior
A traitor may send different values to different lieutenants. This can confuse the system if loyal processes do not compare messages carefully.

### 3.3 Message exchange
Lieutenants share the values they received from the commander. Each loyal lieutenant then collects several values for the same order.

### 3.4 Majority decision
Each loyal lieutenant chooses the majority value from the collected messages. If the number of traitors is limited, loyal lieutenants can still agree on the same decision.

## 4. Observation
With no traitor, all lieutenants decided the commander’s order. When one lieutenant was a traitor and sent flipped values, the loyal lieutenants still reached the same majority decision.

## 5. Conclusion
The lab showed that majority-based message exchange can help loyal processes agree even when some processes are faulty.
