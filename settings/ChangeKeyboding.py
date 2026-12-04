import json
import os
import shutil

path = os.path.expandvars(r"%APPDATA%\Code\User\keybindings.json")
# macOS: os.path.expanduser("~/Library/Application Support/Code/User/keybindings.json")
# Linux: os.path.expanduser("~/.config/Code/User/keybindings.json")

# 备份
shutil.copy(path, path + ".bak")

# 你要的完整快捷键列表 —— 直接覆盖
bindings = [
    [
  {
    "key": "alt+t",
    "command": "runCommands",
    "when": "editorTextFocus&&editorLangId==cpp",
    "args": {
      "commands": [
        "editor.action.selectAll",
        "deleteLeft",
        {
          "command": "editor.action.insertSnippet",
          "args": {
            "name": "CP Template"
          }
        }
      ]
    }
  },
  {
    "key": "ctrl+alt+0",
    "command": "workbench.action.zoomReset"
  },
  {
    "key": "ctrl+numpad0",
    "command": "-workbench.action.zoomReset"
  },
  {
    "key": "alt+j",
    "command": "editor.action.joinLines"
  },
  {
    "key": "ctrl+alt+g r",
    "command": "workbench.action.reloadWindow",
    "when": "false"
  },
  {
    "key": "ctrl+r",
    "command": "-workbench.action.reloadWindow",
    "when": "isDevelopment"
  },
  {
    "key": "ctrl+alt+g ctrl+alt+r",
    "command": "luogu.random"
  },
  {
    "key": "ctrl+alt+g ctrl+alt+g",
    "command": "-luogu.random"
  },
  {
    "key": "ctrl+alt+g ctrl+t",
    "command": "luogu.traininglist"
  },
  {
    "key": "ctrl+alt+g t",
    "command": "-luogu.traininglist"
  },
  {
    "key": "ctrl+alt+g t",
    "command": "luogu.traindetails"
  },
  {
    "key": "ctrl+alt+g ctrl+p",
    "command": "luogu.lastRecord"
  },
  {
    "key": "ctrl+alt+g o",
    "command": "luogu.signout"
  },
  {
    "key": "ctrl+shift+alt+g p",
    "command": "luogu.problemList"
  },
]
]

with open(path, "w", encoding="utf-8") as f:
    json.dump(bindings, f, indent=4, ensure_ascii=False)
    f.write("\n")