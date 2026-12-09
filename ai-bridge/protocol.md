# AI Bridge protocol draft v1

## Event request

    {
      "schema":"loa-ai-event/v1",
      "event_id":"uuid",
      "event_type":"chat_message|proximity|group_state|encounter_start|encounter_end",
      "world":{"map":0,"instance":0,"combat":false},
      "actor":{"guid":"opaque-guid","name":"PlayerName","class":"shaman","is_player":true},
      "recipients":[{"guid":"bot-guid","name":"BotName","class":"warrior","role":"tank"}],
      "context":{"channel":"say","text":"all follow me","group_id":null},
      "constraints":{"max_actions":8,"deadline_ms":7000}
    }

Do not include account credentials, client IPs, or unrelated chat history. GUIDs should be opaque realm-scoped identifiers.

## Allowed model result categories
reply, address_resolution, group_command, target_assignment, social_event, strategy_hint, clarify, ignore.

Example: {"kind":"group_command","command":"follow_master","scope":"party","confidence":0.98}

Example target assignment: {"kind":"target_assignment","assignments":[{"bot_guid":"opaque-dk","target_marker":"skull","mode":"tank"}],"confidence":0.91}

The adapter independently verifies sender permissions, recipients, group membership, bot state, marker existence, target validity and allowlisted actions. Ambiguity yields clarify. Stop is translated into a supported hold/stop state, not raw server-console text.

## Scheduling
- Calls are event-driven and off-thread.
- Limit concurrent generations; coalesce duplicate events.
- Player whisper/explicit commands outrank party instructions, which outrank ambient social chatter.
- Discard stale social output if bot entered combat, joined a group or changed map.
- Apply per-bot/channel cooldowns and realm-wide token budgets.
- Keep compact recent dialogue plus summarized memory, not full realm chat.