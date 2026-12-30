# fcitx5-inlinecand

一个 fcitx5 小插件：把候选词直接显示在应用的预编辑（preedit）文本中，不使用弹出候选框。

显示效果示例：

```
ta  [<1. 他> 2. 她 3. 它]
```

序号的具体样式取决于输入法引擎，尖括号表示当前高亮的候选。

## 依赖

- fcitx5
- CMake 3.16 或更高版本
- 支持 C++20 的编译器

## 安装

### Arch Linux

```bash
makepkg -f
sudo pacman -U fcitx5-inlinecand-*.pkg.tar.zst
```

### 从源码安装

```bash
cmake -B build -DCMAKE_INSTALL_PREFIX=/usr
cmake --build build
sudo cmake --install build
```

## 配置

插件本身没有配置项。要隐藏弹出候选框，需禁用 fcitx5 的 UI 插件。在 `~/.config/fcitx5/config` 中加入：

```ini
[Behavior/DisabledAddons]
0=classicui
1=kimpanel
```

建议将每页候选数设为 5 左右，避免预编辑文本过长。

## 已知限制

- 应用必须支持 preedit，否则看不到候选词。
- 使用客户端输入面板的应用（如部分通过 GTK/Qt IM module 接入的程序）会自行绘制候选框，禁用 `classicui` 对其无效。

## Flatpak 应用

如果一些 Flatpak 应用（如微信）仍弹出自己的候选框，可以尝试改用 IBus 模块（效果取决于应用是否带有该模块）：

```bash
flatpak override --user --env=QT_IM_MODULE=ibus com.tencent.WeChat
flatpak kill com.tencent.WeChat
```
