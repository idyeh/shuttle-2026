# Programming · Closed Loop

A static course website for **Programming · Closed Loop** (编程 · 闭环), covering a 12-loop C programming course through missions, assessments, guides, simulators, and supporting materials.

## View the course

Open [`index.html`](index.html) in a browser, or serve the repository locally:

```bash
python3 -m http.server 8000
```

Then visit <http://localhost:8000/>.

The repository includes `.nojekyll` and is suitable for hosting as a static site with GitHub Pages or another static web host.

## Repository layout

- [`index.html`](index.html) - course home page
- [`syllabus.html`](syllabus.html) - course syllabus
- [`course/`](course/) - course pages, learning loops, assessments, guides, and the Bug Museum
- [`brand/`](brand/) - course branding, CSS, logos, and fonts
- [`site/`](site/) - interactive JavaScript tools and media used by the course
- [`site_libs/`](site_libs/) - third-party and Quarto-generated browser libraries

The learning units are in `course/loops/L01/` through `course/loops/L12/`. Setup and welcome material are in `course/week-00/` and `course/guides/`.

## Development

This checkout is a rendered static site. Its pages are self-contained HTML and use the shared assets in `brand/` and `site_libs/`. Course-specific browser behavior may depend on JavaScript and data files in `site/`.

When changing a page, serve the repository over HTTP rather than using `file://` URLs so relative assets and JavaScript load consistently.
