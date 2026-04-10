# Security Policy

## Supported Versions

| Version | Supported          |
|---------|--------------------|
| 1.0.x   | :white_check_mark: |
| < 1.0   | :x:                |

---

## Reporting a Vulnerability

If you discover a security vulnerability in **pix-client**, please report it responsibly.

We take security seriously even though this is a small desktop application.

### How to Report

**Preferred method:**
- Open a **private vulnerability report** on GitHub:
  → Go to the [Security tab](https://github.com/Wilgat/pix-client/security/advisories) and click **"Report a vulnerability"**

**Alternative methods:**
- Email: `wilgat.wong@gmail.com` or `july.wong@gmail.com`
- Include as much detail as possible:
  - Description of the vulnerability
  - Steps to reproduce
  - Potential impact (e.g., cookie theft, arbitrary code execution, etc.)
  - Suggested fix (if you have one)

We will acknowledge your report within **48 hours** and aim to provide a fix or mitigation plan as soon as possible.

---

## Scope

This security policy covers the **pix-client** desktop application, including:

- The core GTK + WebKit2GTK implementation
- Cookie persistence system (`~/.app/pix-client/cookies/`)
- URL loading and web content handling
- Menu and UI components

---

## What We Consider Security Issues

- Arbitrary code execution via malformed input
- Unauthorized access to user cookies or session data
- Privacy leaks (unintended exposure of user data)
- Sandbox escape or privilege escalation
- Denial of service that crashes the application unexpectedly

**Note:** Since pix-client is a thin wrapper around WebKit, many web-originating issues (e.g., website-specific XSS) should be reported to Pixlr or WebKitGTK upstream instead.

---

## Security Best Practices for Users

- Keep your system packages updated (`libwebkit2gtk-4.1-0` and related libraries)
- Only load trusted URLs in the application
- Regularly review the cookie storage directory: `~/.app/pix-client/cookies/`
- Use the application only for its intended purpose (Pixlr photo editing)

---

## Disclosure Policy

We follow a **coordinated disclosure** approach:
1. We will confirm receipt of your report
2. We will investigate and work on a fix
3. We will credit you (unless you prefer to stay anonymous) when the issue is resolved
4. We will release a fixed version and update this policy if needed

Thank you for helping keep **pix-client** secure! 🙏

---

**Last updated:** April 2026