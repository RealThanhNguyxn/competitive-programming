# Write your MySQL query statement below

with master_table as (
select 
user_id,
session_id,
max(time(event_timestamp)) as max_time,
min(time(event_timestamp)) as min_time,
sum(case when event_type = 'scroll' then 1 else 0 end ) as total_scroll,
sum(case when event_type = 'click' then 1 else 0 end ) as total_click,
sum(case when event_type = 'purchase' then 1 else 0 end ) as total_purchase
from app_events
group by user_id, session_id
)

select
session_id,
user_id,
time_to_sec(timediff(max_time, min_time)) / 60 as session_duration_minutes,
total_scroll as scroll_count
from master_table
where total_click / total_scroll < 0.20
and total_purchase = 0
having session_duration_minutes > 30
and scroll_count >= 5
order by scroll_count desc, session_id asc;
