CREATE TABLE IF NOT EXISTS subjects (
    id INTEGER PRIMARY KEY,
    name TEXT NOT NULL,
    semester INTEGER NOT NULL,
    control_form TEXT DEFAULT 'EXAM'
);

CREATE TABLE IF NOT EXISTS persons (
    id INTEGER PRIMARY KEY,
    name TEXT NOT NULL,
    surname TEXT NOT NULL,
    role TEXT NOT NULL CHECK(role IN ('student', 'teacher'))
);

CREATE TABLE IF NOT EXISTS students (
    person_id INTEGER PRIMARY KEY REFERENCES persons(id) ON DELETE CASCADE,
    group_name TEXT NOT NULL
);

CREATE TABLE IF NOT EXISTS grades (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    student_id INTEGER REFERENCES students(person_id) ON DELETE CASCADE,
    subject_id INTEGER REFERENCES subjects(id) ON DELETE CASCADE,
    value INTEGER NOT NULL CHECK(value BETWEEN 2 AND 5),
    date TEXT DEFAULT '',
    grade_type TEXT DEFAULT 'CURRENT',
    comment TEXT DEFAULT ''
);

CREATE UNIQUE INDEX IF NOT EXISTS idx_grades_unique_final
ON grades(student_id, subject_id)
WHERE grade_type = 'FINAL';

CREATE TABLE IF NOT EXISTS attendance (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    student_id INTEGER REFERENCES students(person_id) ON DELETE CASCADE,
    subject_id INTEGER REFERENCES subjects(id) ON DELETE CASCADE,
    date TEXT NOT NULL,
    lesson_type TEXT NOT NULL,
    status TEXT NOT NULL,
    UNIQUE(student_id, subject_id, date, lesson_type)
);