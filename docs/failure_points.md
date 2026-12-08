# Failure audit
Previous lab did not validate these cases explicitly (missing search returned optional).

| Operation | Failure | New behavior | Guarantee |
|---|---|---|---|
| Construct | Empty code | InvalidRecord | Strong |
| Construct | Empty teacher | InvalidRecord | Strong |
| Construct | Empty room | InvalidRecord | Strong |
| Construct | Pair outside 1-8 | InvalidRecord | Strong |
| Add | Unknown teacher | TeacherNotFound | Strong |
| Add | Occupied room | RoomBusy | Strong |
| Add | Duplicate code | InvalidRecord | Strong |
| Get | Missing code | LessonNotFound | Strong |
| Find | Missing code | Empty optional | Strong |
| Batch | Invalid entry | ScheduleError subtype | Strong |
