-- A Grand Commendation unlocks one permanent faction bonus for the account.
CREATE TABLE IF NOT EXISTS `account_reputation_bonus` (
  `account` INT UNSIGNED NOT NULL,
  `faction` SMALLINT UNSIGNED NOT NULL,
  PRIMARY KEY (`account`, `faction`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
