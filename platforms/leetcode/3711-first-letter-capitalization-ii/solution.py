import pandas as pd

def capitalize_content(user_content: pd.DataFrame) -> pd.DataFrame:
    user_content['converted_text'] = (
        user_content.content_text
                    .str.replace('-', '- ').str.split()
                    .apply(lambda x: [s.capitalize() for s in x])
                    .str.join(' ').str.replace('- ', '-')
    )
    return user_content.rename(columns = {'content_text': 'original_text'})
