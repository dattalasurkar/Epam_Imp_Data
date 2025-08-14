import requests
from bs4 import BeautifulSoup

# URL of the website you want to scrape
url = "https://www.djangoproject.com/"

# Fetch the HTML content of the page
response = requests.get(url)
html_content = response.text  # Get the HTML as a string

# Parse the HTML content
soup = BeautifulSoup(html_content, "html.parser")

# Print the prettified (nicely formatted) HTML
#print(soup.prettify())

# Example: Find the first <h1> tag
# h1_tag = soup.find('h1')
# print(h1_tag.text)  # Extract text inside the <h1> tag


# Example: Find all <a> tags (hyperlinks)
links = soup.find_all('a')

# Loop through and print all hyperlinks
# for link in links:
    # print(link.get('href'))  # Extract the href attribute of <a> tags
    
    
    
# Example: Find all elements with a specific class
elements_with_class = soup.find_all(class_="visuallyhidden")
for element in elements_with_class:
    print(element.text)
    
# Example: Find all <div> elements with a specific class
divs = soup.select("dl.list-links-small")

if(len(divs) == 0):
    print("not found")
    
for div in divs:
    print(div.text)