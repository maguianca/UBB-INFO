package webFTP.pages;

import net.serenitybdd.core.annotations.findby.FindBy;
import net.serenitybdd.core.pages.WebElementFacade;
import net.thucydides.core.pages.PageObject;

public class SearchPage extends PageObject {

    @FindBy(css = "input[name^='searchword'], input[type='text']")
    private WebElementFacade searchInput;

    @FindBy(css = "a[title='Submit (accesskey v)'], input[value='Submit']")
    private WebElementFacade submitButton;

    public void enter_search_query(String query) {
        searchInput.waitUntilVisible().type(query);
    }

    public void click_submit() {
        submitButton.click();
    }
}
