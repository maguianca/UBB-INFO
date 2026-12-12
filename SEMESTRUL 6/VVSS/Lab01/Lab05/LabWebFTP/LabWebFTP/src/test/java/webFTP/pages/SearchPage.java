package webFTP.pages;

import net.serenitybdd.core.annotations.findby.FindBy;
import net.serenitybdd.core.pages.WebElementFacade;
import net.thucydides.core.pages.PageObject;

public class SearchPage extends PageObject {

    @FindBy(name = "search_keyword")
    private WebElementFacade searchKeywordInput;

    @FindBy(xpath = "//*[@id=\"SearchForm\"]/a[2]/img")
    private WebElementFacade searchButton;

    public void enter_keyword(String keyword) {
        searchKeywordInput.type(keyword);
    }

    public void click_search_button() {
        searchButton.click();
    }
}
