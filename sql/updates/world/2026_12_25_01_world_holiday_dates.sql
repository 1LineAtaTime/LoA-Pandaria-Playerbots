-- Holiday dates for 2027-2030. The last ones were from 2019, after them the events drifted away from their season
-- (Lunar Festival and Love is in the Air were both active on Christmas 2026). 2030 is the last year the client can show.
-- date_value: (year - 2000) << 24 | (month - 1) << 20 | (day - 1) << 14 | weekday << 11 | hour << 6. 10:00 is the hour in Holidays.dbc.
DELETE FROM holiday_dates WHERE (id = 181 AND date_id BETWEEN 13 AND 16) OR (id = 201 AND date_id BETWEEN 16 AND 19) OR (id = 321 AND date_id BETWEEN 14 AND 17)
    OR (id = 327 AND date_id BETWEEN 14 AND 17) OR (id = 404 AND date_id BETWEEN 11 AND 14) OR (id = 423 AND date_id BETWEEN 10 AND 13);
INSERT INTO holiday_dates (id, date_id, date_value, holiday_duration) VALUES
-- Noblegarden: the Monday after Easter
(181, 13, 455543424, 0), -- 2027-03-29
(181, 14, 473172608, 0), -- 2028-04-17
(181, 15, 489704064, 0), -- 2029-04-02
(181, 16, 506808960, 0), -- 2030-04-22
-- Children's Week: the first Monday from April 25
(201, 16, 456542848, 0), -- 2027-04-26
(201, 17, 473959040, 0), -- 2028-05-01
(201, 18, 490162816, 0), -- 2029-04-30
(201, 19, 506923648, 0), -- 2030-04-29
-- Harvest Festival: six days before the Mid-Autumn Festival
(321, 14, 461513344, 0), -- 2027-09-09
(321, 15, 478583424, 0), -- 2028-09-27
(321, 16, 495174272, 0), -- 2029-09-16
(321, 17, 511797888, 0), -- 2030-09-06
-- Lunar Festival: the day before the Lunar New Year
(327, 14, 454109824, 360), -- 2027-02-05
(327, 15, 470160000, 360), -- 2028-01-25
(327, 16, 487770752, 360), -- 2029-02-12
(327, 17, 504394368, 360), -- 2030-02-02
-- Pilgrim's Bounty: the Monday before Thanksgiving
(404, 11, 463817344, 0), -- 2027-11-22
(404, 12, 480561792, 0), -- 2028-11-20
(404, 13, 497322624, 0), -- 2029-11-19
(404, 14, 514198144, 0), -- 2030-11-25
-- Love is in the Air: the first Monday from February 3
(423, 10, 454150784, 0), -- 2027-02-08
(423, 11, 470911616, 0), -- 2028-02-07
(423, 12, 487656064, 0), -- 2029-02-05
(423, 13, 504416896, 0); -- 2030-02-04

-- Pilgrim's Bounty had no holiday, so it was not in the calendar and did not use its dates.
UPDATE game_event SET holiday = 404 WHERE eventEntry = 41;

-- These ended in 2010 or 2020 and never started again.
-- Winter Veil: Gifts, until Winter Veil ends on January 2, 06:00
UPDATE game_event SET start_time = '2026-12-25 06:00:00', end_time = '2030-12-31 15:59:00', length = 11520 WHERE eventEntry = 49;
-- New Year's Eve, 22:00 to midnight
UPDATE game_event SET start_time = '2026-12-31 22:00:00', end_time = '2030-12-31 23:59:00' WHERE eventEntry = 6;
-- Fishing Extravaganza, Sunday 14:00 to 16:00, and its announcers from 13:50
UPDATE game_event SET start_time = '2026-12-20 13:50:00', end_time = '2030-12-31 15:59:00' WHERE eventEntry = 14;
UPDATE game_event SET start_time = '2026-12-20 14:00:00', end_time = '2030-12-31 15:59:00' WHERE eventEntry = 15;
-- Kalu'ak Fishing Derby, Saturday 14:00 to 15:00
UPDATE game_event SET start_time = '2026-12-19 14:00:00', end_time = '2030-12-31 15:59:00' WHERE eventEntry = 45;
