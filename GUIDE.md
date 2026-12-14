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
