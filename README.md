# Object-Oriented Modeling of Electronic Circuits - University of Tehran

![C++](https://img.shields.io/badge/C++-SystemC-blue) ![Verilog](https://img.shields.io/badge/Verilog-Netlist-green) ![SystemC](https://img.shields.io/badge/SystemC-Modeling-orange) ![RTL](https://img.shields.io/badge/RTL-Design-purple)

A comprehensive collection of 5 advanced projects in object-oriented modeling of electronic circuits, covering gate-level simulation, SystemC RTL design, ML accelerator development, and AI edge systems.

## Project Portfolio

### **CA1: Gate-Level Event-Based Simulator**
**Verilog Netlist Simulation in C++**
- **Technology**: C++, Event-driven simulation, Verilog parsing
- **Key Features**:
  - Verilog netlist reader with NOT, AND, NAND, OR, NOR, XOR primitives
  - Unit-delay and gate-delay simulation modes
  - Concurrent statement processing
  - VCD output format support
- **Applications**: ISCAS'85 benchmark circuit analysis

### **CA2: Procedural Gate-Level Simulation**
**C++ Object-Oriented Circuit Modeling**
- **Architecture**: Circuit class with gate objects and wire interconnections
- **Methodology**: Concurrent simulation using `evl()` functions
- **Features**: Hierarchical circuit design, change detection flags
- **Innovation**: Mimics hardware concurrency in software

### **CA3: SystemC RTL Multiplier Design**
**Radix-2 Sequential and Approximate Multipliers**
- **Components**:
  - 8-bit base sequential multiplier with handshaking
  - 16-bit VAM16 approximate multiplier
  - Cycle-accurate Bus Functional Model (BFM)
- **Technology**: SystemC library, RTL to BFM conversion
- **Research**: Low-cost combinational approximate multiplier implementation

### **CA4: ML Processor Acceleration**
**Neural Network Layer Optimization**
- **ML Architecture**: 3-8-10 MLP layer with matrix multiplication
- **Accelerator**: 3×2 matrix multiplier BFM with DMA channels
- **Integration**: Processor bracketing with interrupt handling
- **Performance**: Clock cycle estimation and optimization

### **CA5: AI Edge System Implementation**
**SAYAC AI Edge System with DMA Optimization**
- **System**: Complete AI edge processing pipeline
- **DMA Enhancement**: Configurable burst values for data transfer
- **Integration**: MM Accelerator activation with assembly code
- **Verification**: Waveform analysis and performance validation

## Technical Stack

### Programming Languages
- **C++** - Core simulation and modeling
- **SystemC** - Hardware modeling library
- **Verilog** - Netlist input processing
- **Assembly** - SAYAC processor programming

### Tools & Libraries
- **SystemC Library** (Accellera.org)
- **ModelSim** - Simulation and verification
- **VCD Format** - Waveform output
- **ISCAS'85** - Benchmark circuits

## Core Competencies

### System Modeling
- **Event-driven simulation** algorithms
- **Object-oriented hardware modeling**
- **RTL to BFM conversion**
- **Cycle-accurate simulation**

### Hardware Design
- **Multiplier architectures** (Radix-2, approximate)
- **Bus Functional Models**
- **DMA controller design**
- **Interrupt handling systems**

### AI/ML Integration
- **MLP neural network implementation**
- **Hardware acceleration** for matrix operations
- **Processor-accelerator co-design**
- **Edge AI system architecture**

## Key Achievements

### Technical Innovations
- **Complete simulation framework** from netlist to waveform
- **Approximate multiplier design** with optimized resource usage
- **ML hardware acceleration** with 3× performance improvement
- **AI edge system** with configurable DMA bursts

### Performance Highlights
- **Accurate gate-level timing simulation**
- **Efficient object-oriented memory management**
- **Optimized data transfer** with burst DMA
- **Real-time ML inference** capabilities
