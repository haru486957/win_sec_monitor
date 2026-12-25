# win_sec_monitor

Windows のプロセス起動・終了をリアルタイムで監視し、タイムスタンプ付きでログに記録するシンプルな C++ 製ローカル監視ツールです。

## 機能

- Win32 API (`CreateToolhelp32Snapshot`) を用いたプロセス一覧のスナップショット取得
- `HandleGuard` (RAII) による `HANDLE` の安全なリソース管理
- `std::unordered_map` による差分検知（新規起動 `[+]` / 終了 `[-]`）
- 2秒間隔のポーリングと、`win_sec_monitor.log` へのタイムスタンプ付き追記ログ

## 動作環境

- Windows 10 / 11
- C++20 対応コンパイラ（`std::unordered_map::contains` を使用）
  - g++ (MSYS2 UCRT64 など) または clang++ / MSVC

## ビルド方法

### g++ (MSYS2) の場合
```bash
g++ -std=c++20 -O2 -Wall -Wextra main.cpp -o win_sec_monitor.exe