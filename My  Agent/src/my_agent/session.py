import uuid
import json
from pathlib import Path
from dataclasses import dataclass
from typing import Optional, List, Dict
from my_agent.config import CONFIG_DIR

SESSIONS_DIR = CONFIG_DIR / "sessions"
SESSIONS_MAP_FILE = CONFIG_DIR / "sessions_map.json"

@dataclass
class Session:
    id: str
    work_dir: Path
    history_file: Path

    def save_message(self, role: str, content: str):
        """追加一条消息到历史文件"""
        message = {"role": role, "content": content}
        with open(self.history_file, "a", encoding="utf-8") as f:
            f.write(json.dumps(message, ensure_ascii=False) + "\n")

    def load_history(self) -> List[Dict[str, str]]:
        """加载所有历史消息"""
        messages = []
        if self.history_file.exists():
            with open(self.history_file, "r", encoding="utf-8") as f:
                for line in f:
                    if line.strip():
                        messages.append(json.loads(line))
        return messages

    @classmethod
    def create(cls, work_dir: Path) -> "Session":
        SESSIONS_DIR.mkdir(parents=True, exist_ok=True)
        session_id = str(uuid.uuid4())
        history_file = SESSIONS_DIR / f"{session_id}.jsonl"
        history_file.touch()
        cls._update_mapping(work_dir, session_id)
        return cls(id=session_id, work_dir=work_dir, history_file=history_file)

    @classmethod
    def continue_from_workdir(cls, work_dir: Path) -> Optional["Session"]:
        if not SESSIONS_MAP_FILE.exists():
            return None
        try:
            mapping = json.loads(SESSIONS_MAP_FILE.read_text(encoding="utf-8"))
            work_dir_str = str(work_dir.absolute())
            if work_dir_str in mapping:
                session_id = mapping[work_dir_str]
                history_file = SESSIONS_DIR / f"{session_id}.jsonl"
                if history_file.exists():
                    return cls(id=session_id, work_dir=work_dir, history_file=history_file)
        except Exception:
            pass
        return None

    @staticmethod
    def _update_mapping(work_dir: Path, session_id: str):
        data = {}
        if SESSIONS_MAP_FILE.exists():
            try:
                data = json.loads(SESSIONS_MAP_FILE.read_text(encoding="utf-8"))
            except Exception:
                pass
        data[str(work_dir.absolute())] = session_id
        SESSIONS_MAP_FILE.write_text(json.dumps(data, indent=2), encoding="utf-8")