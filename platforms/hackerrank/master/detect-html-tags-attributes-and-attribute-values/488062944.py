from html.parser import HTMLParser

class MyHTMLParser(HTMLParser):
    def handle_starttag(self, tag, attrs):
        print(tag)
        for name, value in attrs:
            print("->", name, ">", value)

    def handle_startendtag(self, tag, attrs):
        print(tag)
        for name, value in attrs:
            print("->", name, ">", value)

parser = MyHTMLParser()
n = int(input())
html = ""
for _ in range(n):
    html += input() + "\n"
parser.feed(html)
