# NULL：不人性化的不轻量语言
## NULL：NULL's User-hostile Lumbering Language
---
(注：这只是我一时兴起想做的一个项目，你最好只把他当成一个玩具)

NULL 是一个面向 Arduino 这种资源受限平台的自定义字节码语言与解释器，项目遵循 LIGHT 设计原则：

- L:
  Lumbering execution is the default: the interpreter favors a simple, heavy fetch-decode-execute loop over clever optimization.
  > 笨重执行是默认：解释器偏爱简单沉重的“取指—译码—执行”循环，而非巧妙优化。
- I:
  Instructions are deliberately explicit and stack-based, with no hidden compact encodings.
  > 指令刻意显式且基于栈，不采用隐藏的紧凑编码。
- G:
  Garbage collection is omitted; memory is fixed, manual, and predictable.
  > 不做垃圾回收；内存固定、手动、可预测。
- H:
  Hostile ergonomics are accepted as a feature: the language refuses to guess what the programmer means.
  > 反人性化被当作特性：语言拒绝猜测程序员意图。
- T:
  Tooling stays minimal and tedious, so the bytecode remains inspectable and deterministic.
  > 工具链保持最小且繁琐，使字节码可检查且确定。

项目正在早期开发阶段，更多信息会随开发进度添加