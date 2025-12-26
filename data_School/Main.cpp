#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
#include <iomanip>

using namespace std;

struct Teacher {
    int id;
    string name;
    int max_hours_per_day;
    vector<int> preferred_days;
    bool busy_slots[5][8] = { false };
};

struct Group {
    int id;
    string name;
    int size;
    int max_hours_per_day;
    int current_hours[5] = { 0 };
};

struct Course {
    int id;
    string name;
    string type;
    int hours_per_week;
    int teacher_id;
    vector<int> group_ids;
    string room_type;
};

struct Room {
    int id;
    string name;
    int capacity;
    string type;
    bool availability[5][8] = { false };
};

struct Timeslot {
    int day;
    int slot;
    int room_id;
    int course_id;
    int teacher_id;
    vector<int> group_ids;
};

class Scheduler {
private:
    vector<Teacher> teachers;
    vector<Group> groups;
    vector<Course> courses;
    vector<Room> rooms;
    vector<Timeslot> schedule;

public:
    void loadTestData() {
        teachers.push_back({ 1, "Ivanov A.P.", 4, {0, 1, 3} });
        groups.push_back({ 101, "ISP-201", 25, 6 });
        rooms.push_back({ 201, "Aud. 201", 30, "lecture_hall" });

        for (int d = 0; d < 5; d++)
            for (int s = 0; s < 8; s++)
                rooms[0].availability[d][s] = true;

        courses.push_back({ 1, "Databases", "lecture", 2, 1, {101}, "lecture_hall" });
    }

    bool isValid(const Course& c, int day, int slot, const Room& r) {
        if (c.room_type != r.type) return false;
        if (!r.availability[day][slot]) return false;

        for (auto& t : teachers) {
            if (t.id == c.teacher_id && t.busy_slots[day][slot]) return false;
        }
        return true;
    }

    void generateSchedule() {
        for (auto& course : courses) {
            int needed_slots = course.hours_per_week;
            int placed = 0;

            for (int d = 0; d < 5 && placed < needed_slots; ++d) {
                for (int s = 0; s < 8 && placed < needed_slots; ++s) {
                    for (auto& room : rooms) {
                        if (isValid(course, d, s, room)) {
                            recordPlacement(course, d, s, room);
                            placed++;
                            break;
                        }
                    }
                }
            }
        }
    }

    void recordPlacement(const Course& c, int d, int s, Room& r) {
        schedule.push_back({ d, s, r.id, c.id, c.teacher_id, c.group_ids });
        r.availability[d][s] = false;
        for (auto& t : teachers) {
            if (t.id == c.teacher_id) t.busy_slots[d][s] = true;
        }
    }

    void printSchedule() {
        string days[] = { "Mon", "Tue", "Wed", "Thu", "Fri" };
        cout << "=== SMART SCHEDULER RESULT ===" << endl;
        cout << left << setw(10) << "Day" << setw(10) << "Time" << setw(15) << "Course ID" << setw(10) << "Room" << endl;

        for (auto& ts : schedule) {
            cout << left << setw(10) << days[ts.day]
                << setw(10) << to_string(ts.slot + 8) + ":00"
                << setw(15) << ts.course_id
                << setw(10) << ts.room_id << endl;
        }
    }
};

int main() {
    Scheduler smartSystem;
    smartSystem.loadTestData();
    smartSystem.generateSchedule();
    smartSystem.printSchedule();
    return 0;
}