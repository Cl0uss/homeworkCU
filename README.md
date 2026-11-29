# Homework Instructions

This repository contains homework for the entire course.

The teacher uploads new homework to the `main` branch.
Each student must create a personal branch and use it
for all homework during the semester.

## 1. First-time setup

You only need to complete this step once.

Accept the GitHub invitation from the teacher.

Clone the repository:

```bash
git clone https://github.com/Cl0uss/homeworkCU.git
cd homeworkCU
```

If you use SSH:

```bash
git clone git@github.com:Cl0uss/homeworkCU.git
cd homeworkCU
```

Create your personal branch:

```bash
git switch -c name-surname
git push -u origin name-surname
```

Replace `name-surname` with your own first and last name.

For example: `john-smith`.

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
5. Write your solution.
6. Test your code locally.
7. Commit and push your solution.

Do not change the automatic tests or workflow files.

## 3. Homework 1 - Hamming Code

Open the `hw1_hamming_code` folder.

Read the PDF and implement the following functions
in `hamming.cpp`:

- encode()
- decode()

Do not change the function names, parameter types
or return types.

### Local testing

Run the following commands on Linux from
the repository root:

```bash
cd hw1_hamming_code
g++ -shared -fPIC hamming.cpp -o hamming.so
python3 test.py
cd ..
```

Your goal is to pass all 144 tests.

### Submit your solution

Run the following commands from the repository root:

```bash
git branch --show-current
git add hw1_hamming_code/hamming.cpp
git commit -m "Complete HW1"
git push
```

You can update your solution and push again
if you need to fix your code.

## 4. Check your automatic test results

After pushing your solution:

1. Open the repository on GitHub.
2. Open the Actions tab.
3. Select the homework workflow.
4. Find the latest workflow run for your branch.
5. Open the test job.
6. Open the test results.

A green check means that all tests passed.

A red cross means that the workflow failed.

Read the test results, fix your code and push again
if necessary.

## 5. Receive new homework

When the teacher uploads new homework to the main branch,
you do not need to clone the repository again.

You do not need to create another branch.

First, make sure you are on your personal branch
and your previous work is committed.

```bash
git switch name-surname
git status
git fetch origin
```

For example, if the teacher uploads HW2,
copy the new homework folder:

```bash
git restore --source=origin/main -- hw2/
```

Copy the new workflow:

```bash
git restore --source=origin/main -- .github/workflows/hw2_test.yml
```

Save the new homework in your branch:

```bash
git add hw2/ .github/workflows/hw2_test.yml
git commit -m "Receive HW2"
git push
```

Now you can start working on HW2.

Use the actual folder and workflow names provided
by the teacher for each new homework.

Your previous homework will remain unchanged.

Do not run the restore commands again after you
start writing your solution. They may overwrite your code.

## 6. Important rules

- Use only your personal branch.
- Use the same branch for the entire semester.
- Never push to the main branch.
- Never modify another student's branch.
- Never copy another student's solution.
- Do not create Pull Requests.
- Do not merge branches.
- Do not modify automatic tests.
- Do not modify GitHub Actions workflows.
- Check your test results after every submission.

The teacher will check your source code and automatic
test results directly in your personal branch.