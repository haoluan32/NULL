# NULL：不人性化的不轻量语言
## NULL：NULL's User-hostile Lumbering Language
---
(注：这只是我一时兴起想做的一个项目，你最好只把他当成一个玩具)

## 简介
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

## 计划的功能
- [x] 完整的内存访问及运算
- [ ] 通过中间层访问宿主硬件
- [ ] 为 NULL 设计的编译器

## 文档
在[doc](./doc/)下有文档可供查阅的文档
> 注：文档由AI查阅代码编写，可能与实际代码存在出入，请以实际代码为准 \
> 同时你可以提交 Issue 要求开发者修改文档的错误或提交 PR 修改错误的文档

## 许可证
NULL 解释器及其源码本身按 EPL-2.0 发布
> 注：使用 NULL 语言开发的程序，不因使用 NULL 语言而被迫采用 EPL-2.0。 \
> EPL-2.0 仅约束 NULL 项目本身及其受许可代码的修改与分发。
