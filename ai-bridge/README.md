# AI Bridge scaffold

Initial isolated integration layer for Pandaria Playerbots. It does not replace combat/movement or call an LLM from the world update thread. The worldserver adapter is a later C++ integration milestone.

## Topology
- Mac/worldserver: compact authenticated event requests asynchronously; consumes validated intent/reply results.
- Windows: local llama.cpp OpenAI-compatible endpoint plus this lightweight gateway.
- Existing Playerbot AI remains authoritative for movement, combat, rotations, pathing and execution.

## Windows setup
1. Install Python 3.11+.
2. Start llama-server on loopback, e.g. http://127.0.0.1:8080.
3. In PowerShell:

   $env:AI_BRIDGE_TOKEN = "replace-with-long-random-secret"
   $env:LLAMA_BASE_URL = "http://127.0.0.1:8080"
   $env:AI_BRIDGE_MAX_CONCURRENCY = "2"
   python .\ai-bridge\windows\gateway.py

4. For Mac access, firewall inbound TCP 8787 to Mac's address and use a strong token. Never expose this to the Internet.

Health GET /health; proxy POST /v1/chat/completions.

Protocol and safety are described in protocol.md. Model output must be validated by C++ against an allowlist; never execute model text as commands or code.

## Milestones
M0 scaffold and protocol. M1 C++ async queue/client integrated into actual Playerbot chat/event hooks. M2 natural-language command resolution and safe dispatch. M3 social scheduler/persona/memory. M4 encounter profiles. M5 management UI and metrics.

No worldserver hook is claimed complete in this scaffold.