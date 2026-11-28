# UTMS

A C++20 web application combining a university course management system with basic social features, built for the Advanced Programming course (Assignment 6, University of Tehran) using the APHTTP server library.

The assignment specifications for all three phases (CLI core, course channels/TA forms, and the final HTTP web interface implemented here) are in `description/`.

## Features

- **User roles**: Student, Professor, and default Admin (`id: 0`, `password: UT_account`).
- **Common**: Login/logout with session tracking, profile photo upload/removal (`.png`), posting text with optional `.png` images, viewing offered courses, and searching users' personal pages.
- **Admin**: Add new course offerings (checks professor major eligibility and class schedule conflicts).
- **Student**: Enroll in offered courses (checks semester prerequisite, major eligibility, and class/exam time conflicts), drop courses, and view enrolled courses.

## Build & Run

Requires `g++` with C++20 support and `make`.

```bash
make
./utms.out file/majors.csv file/students.csv file/courses.csv file/professors.csv 5000
```

Then open `http://localhost:5000` in a browser.

### Command-line Arguments

```text
./utms.out <majors_csv> <students_csv> <courses_csv> <professors_csv> <port>
```

Sample CSV files are provided in `file/`:
- `majors.csv`: `mid,major`
- `students.csv`: `sid,name,major_id,semester,password`
- `courses.csv`: `cid,name,credit,prerequisite,majors_id` (semicolon-separated major IDs)
- `professors.csv`: `pid,name,major_id,position,password`

## Project Layout

- `cpp/`, `hpp/` — Core domain logic (`Utms`, `User`, `Student`, `Professor`, `Course`) and HTTP handlers
- `server/`, `utils/` — APHTTP web server framework
- `static/` — HTML pages, stylesheets, and static assets
- `file/` — Sample CSV datasets
- `image/` — Uploaded profile and post images (cleared on startup, except the default avatar)
- `description/` — Assignment PDF descriptions (Phases 6.1, 6.2, 6.3)
