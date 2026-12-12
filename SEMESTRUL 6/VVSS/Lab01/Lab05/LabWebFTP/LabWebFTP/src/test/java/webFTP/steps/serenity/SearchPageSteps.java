package webFTP.steps.serenity;

import net.thucydides.core.annotations.Step;
import webFTP.pages.SearchPage;

public class SearchPageSteps {

    SearchPage searchPage;

    @Step
    public void search_for(String keyword) {
        searchPage.enter_keyword(keyword);
        searchPage.click_search_button();
    }
}
