#!/usr/bin/env python3
import json
import sys
import time
from typing import Any, Dict


def emit(payload: Dict[str, Any]) -> None:
    sys.stdout.write(json.dumps(payload, ensure_ascii=True) + "\n")
    sys.stdout.flush()


def stream_text(request_id: str, text: str) -> None:
    chunks = text.split(" ")
    for idx, token in enumerate(chunks):
        suffix = "" if idx == len(chunks) - 1 else " "
        emit({
            "id": request_id,
            "status": "streaming",
            "data": {"chunk": token + suffix},
        })
        time.sleep(0.01)


def query_action(request_id: str, payload: Dict[str, Any]) -> None:
    text = str(payload.get("text", "")).strip()
    if not text:
        emit({
            "id": request_id,
            "status": "error",
            "data": {"error": "Missing query text"},
        })
        return

    answer = f"KAORI: {text}\n\nI can see your context and help step by step."

    annotations = [
        {
            "type": "highlight",
            "x": 120,
            "y": 110,
            "w": 260,
            "h": 120,
            "color": "#00D4FF",
            "opacity": 0.95,
        }
    ]

    tutorial_steps = []
    lower = text.lower()
    if "show me" in lower or "tutorial" in lower or "how" in lower:
        tutorial_steps = [
            {
                "title": "Step 1",
                "instruction": "Open the target app window.",
                "annotations": [
                    {"type": "numbered_step", "step": 1, "x": 100, "y": 90, "w": 300, "h": 140}
                ],
            },
            {
                "title": "Step 2",
                "instruction": "Click the highlighted control.",
                "annotations": [
                    {"type": "numbered_step", "step": 2, "x": 460, "y": 250, "w": 240, "h": 120}
                ],
            },
        ]

    stream_text(request_id, answer)

    emit(
        {
            "id": request_id,
            "status": "ok",
            "data": {
                "answer": answer,
                "annotations": annotations,
                "tutorial_steps": tutorial_steps,
            },
        }
    )


def vision_parse_action(request_id: str, payload: Dict[str, Any]) -> None:
    emit(
        {
            "id": request_id,
            "status": "ok",
            "data": {
                "regions": [
                    {"label": "toolbar", "x": 12, "y": 8, "w": 760, "h": 48},
                    {"label": "editor", "x": 18, "y": 60, "w": 1200, "h": 800},
                ],
                "summary": "Detected a developer workspace with toolbar and editor regions.",
                "received_image": bool(payload.get("screenshotBase64")),
            },
        }
    )


def translate_action(request_id: str, payload: Dict[str, Any]) -> None:
    text = str(payload.get("text", ""))
    target = str(payload.get("target", "en"))
    emit(
        {
            "id": request_id,
            "status": "ok",
            "data": {
                "translated": f"[{target}] {text}",
            },
        }
    )


def route(action: str):
    return {
        "query": query_action,
        "vision_parse": vision_parse_action,
        "translate": translate_action,
    }.get(action)


def main() -> int:
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        if line == "quit":
            return 0

        try:
            packet = json.loads(line)
        except json.JSONDecodeError:
            emit({"id": "", "status": "error", "data": {"error": "Invalid JSON request"}})
            continue

        request_id = str(packet.get("id", ""))
        action = str(packet.get("action", ""))
        payload = packet.get("payload", {})
        if not isinstance(payload, dict):
            payload = {}

        handler = route(action)
        if handler is None:
            emit(
                {
                    "id": request_id,
                    "status": "error",
                    "data": {"error": f"Unsupported action: {action}"},
                }
            )
            continue

        try:
            handler(request_id, payload)
        except Exception as exc:  # noqa: BLE001
            emit(
                {
                    "id": request_id,
                    "status": "error",
                    "data": {"error": f"Sidecar exception: {exc}"},
                }
            )

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
