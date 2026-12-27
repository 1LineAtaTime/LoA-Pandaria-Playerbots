-- .instance unbind also clears the lock of the selected player's group.
UPDATE `command` SET `help` = 'Syntax: .instance unbind <mapid|all> [difficulty]\r\n  Clear all/some of player''s binds and of the binds of the player''s group.\r\n  Skips the map the player is in, and group binds to an instance that still has players inside.' WHERE `name` = 'instance unbind';
