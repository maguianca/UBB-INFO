package webFTP.steps.serenity;

import net.thucydides.core.annotations.Step;
import webFTP.pages.SearchPage;

public class SearchPageSteps {

    SearchPage searchPage;

    @Step
    public void enter_search_query(String query) {
        searchPage.enter_search_query(query);
    }

    @Step
    public void click_submit() {
        searchPage.click_submit();
    }

    @Step
    public void perform_search(String query) {
        enter_search_query(query);
        click_submit();
    }
}
