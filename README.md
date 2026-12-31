# Piccolo 编辑器 · 变换撤销与重做

基于 [BoomingTech/Piccolo](https://github.com/BoomingTech/Piccolo/tree/f5053707fed4d3f94d270a436fb0d3a8ae54e3e5) 的 GAMES104 教学引擎扩展。在场景中拖动物体，或在 `Components Details` 面板调整变换后，可以用 **Ctrl + Z** 撤销、**Ctrl + Y** 重做。一次连续拖动只占一条历史记录。

[查看相对上游的代码改动](https://github.com/PasenPassion/Piccolo/compare/f5053707fed4d3f94d270a436fb0d3a8ae54e3e5...main) · [上游说明与跨平台构建指南](README.upstream.md) · [MIT 许可证](LICENSE)

## 新增功能

| 编辑操作 | 历史记录的行为 |
| --- | --- |
| 在场景视口用 Trans、Rotate、Scale 拖动坐标轴 | 按下鼠标左键时记住起始状态，松开时保存最终状态。拖回原值不会产生新记录。 |
| 在组件面板编辑 X、Y、Z 分量 | 将一次控件编辑合并为一步。点击轴按钮重置分量也能撤销。 |
| 撤销后切换选中对象 | 命令仍作用于原来编辑的对象。对象已被销毁时会跳过应用。 |
| 撤销后进行新的变换 | 清空旧的重做记录，最多保留最近 100 条撤销记录。 |

当前历史记录仅覆盖物体的位置、旋转和缩放。创建、删除物体及材质编辑不在此范围内，历史记录也不会随场景保存。

## 试一次连续撤销

1. 在编辑模式下选中一个物体，用 **Trans** 拖动它，松开鼠标。
2. 在 **Components Details** 中改变一个缩放分量，结束编辑。
3. 按一次 **Ctrl + Z**，缩放应恢复，物体仍在移动后的位置。再按一次，物体应回到起点。
4. 按两次 **Ctrl + Y**，依次重做移动和缩放。

## 实现入口

- [命令与历史栈](engine/source/editor/include/editor_undo_redo.h) · [实现](engine/source/editor/source/editor_undo_redo.cpp)　`TransformCommand` 用弱引用关联目标，保存操作前后的位移、四元数旋转和缩放。已经在界面中生效的操作直接入栈，避免重复执行。
- [场景管理](engine/source/editor/source/editor_scene_manager.cpp)　记录变换起止状态，撤销和重做后刷新当前选中物体的矩阵。
- [视口输入](engine/source/editor/source/editor_input_manager.cpp) · [组件面板](engine/source/editor/source/editor_ui.cpp)　处理快捷键、坐标轴拖动、分量编辑和重置。

## Windows 构建

安装 Visual Studio 2019 或更新版本的 C++ 开发工具、CMake 3.19 或更新版本及 Git。在仓库根目录运行 `build_windows.bat`，或执行以下命令。

```powershell
cmake -S . -B build
cmake --build build --config Release
.\bin\PiccoloEditor.exe
```

本分支还将 JoltPhysics 中的等待时间改为显式的 `std::chrono::microseconds(100)`，调整了 tinyobjloader 的 CMake 版本声明及项目的 clang-format 配置。原项目的构建说明、参考资料和常见问题保留在 [README.upstream.md](README.upstream.md)。
