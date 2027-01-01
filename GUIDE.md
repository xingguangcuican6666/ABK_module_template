# 构建模块实作 / Build module walkthrough

```text
.
├── README.md
├── GUIDE.md
├── module.prop
├── patchpack.json
├── files/note.txt
└── patches/
    ├── common/001-all.patch
    ├── 6.1/001-line.patch
    ├── 6.1.118/001-exact.patch
    └── android14-6.1/001-android.patch
```

## 1. SDK

[清单](module.prop)声明身份和优先级。[补丁包](patchpack.json)按数组顺序执行。第一步从模块仓库复制 [note.txt](files/note.txt) 到内核树的 Documentation/abk-example-sdk.txt，第二步向该文件追加一行。copy 拒绝覆盖已有文件，append 遇到已有文本会跳过。改路径时两个步骤一起改。示例只写文档，不参与内核编译。

[The manifest](module.prop) declares identity and priority. The [patch pack](patchpack.json) first copies [note.txt](files/note.txt) from this repository to Documentation/abk-example-sdk.txt in the kernel tree, then appends a line. Copy rejects existing destinations. Append skips text already present. Change both paths together. These text files do not enter the kernel build.

需要修改已有文件时，用下面的对象替换第二步。找不到 old 时默认报错，适合发现源码变化。需要源码扩展时另见 [NyaSU SDK](https://github.com/xingguangcuican6666/NyaSU/tree/main/sdk)。声明式模块无需 hooks.toml 和 src/。

To edit existing text, replace step two with this object. A missing anchor fails by default, exposing source drift. See the SDK link above for source extensions. Declarative packs do not require hooks.toml or src/.

```json
{"op":"replace","path":"common/Documentation/abk-example-sdk.txt","old":"copy example","new":"replacement example"}
```

## 2. Linux 原生补丁 / Native Linux patches

在干净的内核 Git 仓库根目录运行以下命令。先把 MODULE 改成模板克隆的绝对路径。示例创建新的原生补丁，文件名数字控制同目录顺序。已有文件可直接编辑后执行 git diff。新增文件先用 git add -N 让 Git 将其纳入差异。

Run in a clean kernel Git checkout. Set MODULE to the absolute module checkout path. Numeric prefixes control ordering within each directory. For tracked files, edit and export the diff directly. Use git add -N for new files so Git includes them.

```sh
MODULE=/absolute/path/to/my-module
printf '%s\n' 'My build note' > Documentation/my-note.txt
git add -N Documentation/my-note.txt
git diff -- Documentation/my-note.txt > "$MODULE/patches/common/002-note.patch"
```

在另一份干净的内核源码中检查补丁。原生路径从 a/Documentation 开始。SDK 路由补丁多一层 common，使用第二条命令检查。不要把同一改动同时放入两个目录。

Check in a second clean kernel checkout. Native diffs start at a/Documentation. SDK routed patches include an extra common component. Use the second command for those. Never put the same change in both paths.

```sh
git apply --check "$MODULE/patches/common/002-note.patch"
git apply --check -p2 "$MODULE/patches/android14-6.1/001-android.patch"
```

## 3. 匹配结果 / Expected selection

| 内核 / Kernel | SDK | common | 6.1 | 6.1.118 | android14-6.1 |
| --- | --- | --- | --- | --- | --- |
| android14 6.1.118 | ✓ | ✓ | ✓ | ✓ | ✓ |
| android14 6.1.119 | ✓ | ✓ | ✓ | — | ✓ |
| android15 6.6.50 | ✓ | ✓ | — | — | — |

ABK 会依次累加 SDK 步骤、三个原生目录和 Android 路由目录。原生目录只读取直接子文件 *.patch，路由目录也接受 *.diff。LTS 的 X 从源码 Makefile 解析。未匹配的目录只会跳过，若要禁止其他版本，请在 module.prop 写 abkKernels=6.1。日志中的步骤数包含 SDK 步骤，不能直接当成补丁文件数。

ABK adds SDK steps, the three matching native directories and the Android-specific directory in that order. Native directories accept direct *.patch files only. Routed directories also accept *.diff. LTS resolves X from the kernel Makefile. Unmatched directories are skipped. Set abkKernels=6.1 in module.prop to reject other kernel lines. Logged step counts include SDK operations.

## 4. 发布前裁剪 / Before publishing

- 纯声明式：删除 patches/。For SDK-only changes, remove patches/.
- 纯原生：保留 module.prop 和三个原生补丁目录，删除 patchpack.json、files/ 及 Android 路由示例。For native-only changes, keep the manifest and native directories, remove the pack, files/ and the routed example.
- 混合：替换所有示例文本，保证各步骤没有重复修改。For hybrid modules, replace all samples and avoid overlapping edits.
- 模块集：[独立选择说明 / Child selection](https://github.com/xingguangcuican6666/ABK/blob/dev/docs/templates.md)。子项选择只筛选带 child 的 SDK 步骤。Native patches and untagged steps remain shared.

<a id="plugin-settings"></a>
## 可选插件设置 / Optional plugin settings

同一份插件代码用于不同 Root 方案，所有补丁均应用到 common。SDK 由 NyaSU 仓库托管。默认模板不注册设置。需要支持插件 API v1 的 ABK 构建宿主和 SDK。

1. 将 [可选补丁包](files/settings/patchpack.settings.json) 复制为根目录的 patchpack.json，或合并其中的两个步骤到已有 steps 数组。
2. 在根目录 module.prop 中追加以下字段。不要为设置功能限制 abkRoots。

```properties
abkSettings=files/settings/settings.json
abkControlApi=1
```

3. 将[驱动](files/settings/example_build_note.c)中的 .id 与 module.prop 的 id 保持一致。自建插件还应使用独立的文件名、目标文件名和日志前缀。
4. 调整[声明](files/settings/settings.json)及对应的回调。插件 ID 和键限 1–48 个 ASCII 字母、数字、点、下划线或短横线。同一插件的键不得重复。整数范围和枚举在 SDK、内核和客户端校验。回调返回 0 或负 errno，不能重入插件注册表。初始化默认值由驱动提供，恢复默认值依次写入声明中的初始值。
5. 构建、刷入后，打开 ABK 设置中的「插件设置」。开启 Log changes，Messages this boot 应增加。修改日志格式、间隔和上限，重新进入页面核对实际值。重置不会修改只读计数。示例重启后恢复初始状态。

有 Root Provider 的设备沿用 ABK Control 的鉴权。None 可编入相同的插件和核心，系统需为受信任的管理器配置独立设备访问权限。无授权时无入口。不要向普通应用开放设备节点。

### English

The same common-tree driver works independently of the Root provider. With an ABK v1 build host and SDK, replace patchpack.json with files/settings/patchpack.settings.json and add the two properties above. Match .id to the manifest id. Use unique filenames. Keep callback data alive and never reenter the registry. Callbacks return zero or negative errno. The driver sets boot defaults. Reset writes the declared defaults and skips read-only counters.

Flash the resulting kernel and open Settings → Plugin settings. Enabling logging increments the message counter. The example resets on reboot. Existing providers authenticate through ABK Control. A standalone system must explicitly provision the trusted manager for access. Unmodified templates register nothing.

### 跨重启保存 / Persistence

默认示例使用 `"storage": "runtime"`。如需由 ABK 在用户解锁后恢复已修改的设置，将 settings.json 根节点的 storage 改为 persistent，重新构建并刷入。在 ABK 中修改日志格式和日志上限，重启并解锁，核对两个值。只读计数不会被写入。点击恢复默认后再次重启，不应恢复旧值。应用被强行停止、启动广播受限或权限尚未就绪时，请打开设置页触发补偿读取。内核版本或插件描述变化后重新配置。插件自行持久化时使用 plugin。

Use runtime for boot defaults, persistent for ABK-managed restoration of verified edits after unlock, or plugin for driver-managed storage. Restore requires a compatible app and SDK. Never rely on the app to initialize the driver during early boot.

### 页面联动 / Display rules

示例在 i18n 中提供中文和俄文，未匹配时使用原文。开启日志后，visibleWhen 会显示格式、间隔和上限。条件只能引用之前声明的开关（0 或 1）或单选值。隐藏项保留原值。需要下次启动生效的可写项可声明 restartRequired 为 true，驱动应保存待生效值并允许立即回读，客户端仅提示。

The sample translates labels with i18n. Enable logging to reveal the dependent controls. Conditions can refer to earlier switches or select fields. A restartRequired flag only displays a notice. Drivers must expose the staged value immediately.
