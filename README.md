# ABK 外部模块模板

用 **Use this template** 创建公开仓库，保留 main。修改 module.prop 的 id、名称、描述和版本，替换 patchpack.json 中的演示步骤。每次更新递增 versionCode。

在使用 ABK 构建工作流的工作区打开模块配置，从自定义地址添加你的仓库。示例会在隔离源码树的 common/Makefile 末尾写入一行注释，不改变编译选项。构建日志中应出现模块 ID。不要与另一个使用相同 ID 的副本一同选择。

发布时在模块目录中登记仓库 URL、相同 ID 和版本。仅需一个模块时无需 module.conf。

[ABK](https://github.com/xingguangcuican6666/ABK) · [开发指南](https://github.com/xingguangcuican6666/ABK/blob/codex/abk-ui-build-flow/docs/templates.md)
