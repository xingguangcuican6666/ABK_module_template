# ABK 外部模块模板

用 **Use this template** 创建公开仓库，保留 main。修改 module.prop 的 id、名称、描述和版本，替换 patchpack.json 中的演示步骤。每次更新递增 versionCode。

在使用 ABK 构建工作流的工作区打开模块配置，从自定义地址添加你的仓库。示例会在内核源码树的 Documentation/ 写入示例文本，不改变编译选项。构建日志中应出现模块 ID。不要与另一个使用相同 ID 的副本一同选择。

发布时在模块目录中登记仓库 URL、相同 ID 和版本。仅需一个模块时无需 module.conf。

## English · External build module

Create a public repository from this template and keep main. Choose a unique module.prop ID, update the name and description, and increase versionCode for each release. Add the URL under custom module addresses in an ABK kernel workspace. The example writes text files under Documentation/ in the kernel source tree. Look for example_build_note in the build log. Do not select two copies with the same ID.

Publish the repository URL, ID and version in your catalog. A standalone module needs no module.conf.

[ABK](https://github.com/xingguangcuican6666/ABK) · [开发指南](https://github.com/xingguangcuican6666/ABK/blob/dev/docs/templates.md)

[完整目录与补丁教程 / SDK and Linux patch walkthrough](GUIDE.md)

## 可选的设备端插件设置 / Optional device settings

默认模板不注册设置。需要在刷入内核后显示原生开关时，参照 [插件设置示例](GUIDE.md#plugin-settings)。无需伴生应用或 WebUI。

The default pack registers no settings. Follow the [plugin example](GUIDE.md#plugin-settings) for a native switch after flashing. No companion app or WebUI is required.
