# UART Driver Architecture

To handle as many kernel scenarios as possible in the best way, the UART driver covers 2 main situations:

1. Normal execution flow.
2. Kernel panics and faults.

For these situations, the driver provides 2 implementations.

## 1. Normal Execution Flow: Interrupt-Driven

This implementation uses an interrupt-driven TX model.

### 1.1 Execution Sequence

1. The program requests to send a certain number of bytes.
2. The driver places the data into a software buffer.
3. If the hardware FIFO can accept the bytes, the driver transfers them.
4. If the FIFO cannot accept all of them, the driver enables the transmit (TX) interrupt and returns control to the caller.
5. When the UART signals that it can accept more data, the Interrupt Service Routine (ISR) transfers additional bytes.
6. Once the software buffer is empty, the ISR disables the transmit interrupt.

### 1.2 TX Conceptual Flow

```
Program: Transmit Request
       │
       ▼
TX Software Buffer
       │
       ▼
   UART FIFO  ◄───┐
       │          │ (TX Interrupt: triggers when FIFO can accept more data)
       ▼          │
Serial Transmission ──┘
```

When the FIFO can accept more data, the driver is invoked via the interrupt and continues the transfer.

### 1.3 Key Considerations & Interface Contract

* **Non-blocking Caller:** The calling program does not block and resume. Instead, the program immediately returns from the function, and the ISR intervenes asynchronously when needed.
* **TX vs. RX:** This flow specifically describes transmission (TX). Reception (RX) presents a different challenge: preventing data loss if the program does not consume incoming data fast enough.
* **Interface Contract (TBD):** To complete the specification, the function's guarantees to the caller upon returning must be explicitly defined:
  * Have all requested bytes been copied into the internal software buffer?
  * Can the caller immediately modify or free its source buffer?
  * What happens if the TX software buffer is full (e.g., does it return an error code or perform a partial write)?
  * Is the transmit function reentrant / safe to be invoked from within another ISR?

## 2.0 Blocking Polling

This mode is intended to be executed in the second case (kernel panics and faults) to operate independently of the scheduler and the interrupt subsystem, while still relying on the underlying hardware state (such as peripheral clocks and UART availability).

### 2.1 Infinite Loop Handling & Timeout Semantics

To prevent the UART from executing an infinite loop (which would hang the CPU), the driver manages this case by implementing a timeout condition alongside the normal exit condition.

* **Maximum Wait Limit:** This condition dictates that after a certain amount of time ($x$), the loop must stop. This timeout acts as an upper bound on waiting rather than a guarantee that the transmission will complete within that timeframe.
* **Timeout Granularity (TBD):** The architecture must explicitly define whether the timeout applies *per single byte* or across the *entire transmit operation*, as these lead to significantly different behaviors during a panic.

### 2.2 Performance

`This section is for informational purposes only; these are not official data or benchmarks.`

This driver implementation is slower; transmitting a single byte may require over a millisecond. Note that the values below represent the physical serial transmission time on the wire, not the total driver execution time (which also includes polling overhead, MMIO accesses, and error handling).

| Baud Rate | Frame Format | Wire Transmission Time per Byte |
| :--- | :--- | :--- |
| 9,600 bps | 8N1 (10 bits) | ~1.04 ms (1,041.7 $\mu$s) |
| 115,200 bps | 8N1 (10 bits) | ~86.8 $\mu$s |
| 921,600 bps | 8N1 (10 bits) | ~10.85 $\mu$s |

These values are defined by the equation:

$$\text{Wire Transmission Time per Byte} = \frac{\text{Bits per Frame}}{\text{Baud Rate}}$$

## Note & Architectural Decisions

The actual implementation of this separation is up to the kernel or the systems that use the driver. 

* **Mode Selection (TBD):** The architecture will need to make explicit how the caller selects between the two modes—for instance, whether the driver exposes two distinct APIs (e.g., `uart_write()` vs. `uart_write_panic()`) or two selectable backend implementations under a unified interface.