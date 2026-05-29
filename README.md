# TinyPacket

`TinyPacket` is a bare-metal, ultra-lightweight C++ abstraction layer designed for asymmetric communication between two Microcontrollers (MCUs) sharing a physical register bus (e.g., Dual-Port RAM, shared SPI/I2C registers, or an FPGA bridge). 

It utilizes `volatile` hardware memory tracking to safely coordinate raw byte transfers without compiler optimization interference.

---

## 📊 Shared Register Memory Map

The protocol controls state transitions and passes data using a raw pointer layout starting at offset `0`:

| Memory Index | Protocol Component | Handshake Role |
| :--- | :--- | :--- |
| `r[0]` | **Signal State** | Monitors peripheral initialization (`init` / `deinit` / `read_sig`) |
| `r[1]` | **Base State** | Coordinates write readiness and transfer completion gates |
| `r[2]` | **Counter Validation** | Hardware-level gate; must be `1` to authorize data operations |
| `r[3]` onwards | **Data Payload** | Destination zone for continuous raw data writes |

---

## 🔄 Protocol State Flow

This protocol is designed under an **asymmetric operational constraint**. The Reader MCU executes a read-only cycle and drops control, relying on external hardware or out-of-band master resetting to toggle state registers back to an active write-ready status.

1. **Write Initialization:** The Writer MCU checks `r[0]`. If clear, it runs `init()` and switches control to a write-wait window.
2. **Data Streaming:** Payload bytes are transferred directly into `r[3 + i]`. 
3. **Handover:** The Writer calls `wait_read()`, lowering `r[1]` to `0` to flag the Reader.
4. **Consumption & Drop:** The Reader extracts data via `read_data()` and invokes `finish_reading()` to gracefully park the register state.

---

## ⚠️ Implementation Notes

* **External Boundary Controls:** This class operates with raw pointer speeds and relies on the calling application to guarantee that incoming data `size` fits within the hardware's allocated memory footprint.
* **Volatile Architecture:** All logic routes directly to physical addresses; memory operations bypass CPU caching to ensure cross-core visibility.
