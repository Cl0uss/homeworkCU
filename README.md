# Homework Instructions

This repository contains homework for the entire course.

The lecturer uploads new homework to the `main` branch.
Each student must create a personal branch and use it
for all homework during the semester.

## 1. First-time setup

You only need to complete this step once.

Accept the GitHub invitation from the lecturer.

Clone the repository:

```bash
git clone git@github.com:Cl0uss/homeworkCU.git
cd homeworkCU
```

Create your personal branch.

Replace `name-surname` with your own first and last name.

```bash
git switch -c name-surname
git push -u origin name-surname
```

Check your current branch:

```bash
git branch --show-current
```

Make sure you are on your personal branch.

## 2. Complete your homework

1. Open the homework folder.
2. Read the PDF instructions.
3. Understand the task.
4. Open the source code file.
5. Write your code only where you see `TODO`.
6. Save your changes.
7. Commit and push your solution.

Do not change the existing function names, parameter types
or return types.

Do not modify automatic tests or workflow files.

## 3. Submit your homework

Make sure you are on your personal branch:

```bash
git branch --show-current
```

Check your changes:

```bash
git status
```

Commit and push your solution:

```bash
git add .
git commit -m "Complete homework"
git push
```

Automatic tests will start on GitHub when you push
changes to the homework source files.

## 4. Check your automatic test results

After pushing your solution:

1. Open the repository on GitHub.
2. Open the **Actions** tab.
3. Select the homework workflow.
4. Find the latest workflow run for your branch.
5. Open the test job.
6. Check the test results.

- Green check: all tests passed.
- Red cross: the workflow failed.

If your code does not pass all tests, read the test
results, fix your code, commit and push again.

Your goal is to pass all automatic tests.

## 5. Receive new homework

When the lecturer uploads new homework to the `main` branch,
continue using your existing personal branch.

Do not clone the repository again.
Do not create a new branch.

Make sure your previous work is committed.

```bash
git switch name-surname
git status
git fetch origin
```

Copy the new homework folder from the `main` branch.

For example, for Homework 2:

```bash
git restore --source=origin/main -- hw2/
```

Copy the corresponding workflow file:

```bash
git restore --source=origin/main -- .github/workflows/hw2_test.yml
```

Use the actual folder and workflow names provided
by the lecturer.

Save the new homework in your personal branch:

```bash
git add .
git commit -m "Receive new homework"
git push
```

Now you can start working on the new homework.

Your previous homework will remain unchanged.

Do not run the restore commands again after you start
writing your solution. They may overwrite your code.

## 6. Important rules

- Work only in your personal branch.
- Use the same branch for the entire semester.
- Write code only where you see `TODO`.
- Never push to the `main` branch.
- Never modify another student's branch.
- Never copy another student's solution.
- Do not create Pull Requests.
- Do not merge branches.
- Do not modify automatic tests.
- Do not modify GitHub Actions workflows.
- Check your automatic test results after every submission.

The lecturer will check your source code and automatic
test results directly in your personal branch.